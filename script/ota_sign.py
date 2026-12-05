"""Sign the app ELF as an MCUboot image (internal MRAM, swap, slot 0x70000).

  python script/ota_sign.py app/Debug/rx74m_tftp_ota_demo.elf --version 1.0.0 --confirm -o out/app_v1_confirm.bin
  python script/ota_sign.py app/Debug/rx74m_tftp_ota_demo.elf --version 2.0.0 --pad     -o out/app_v2_pad.bin
  python script/ota_sign.py app/Debug/rx74m_tftp_ota_demo.elf --version 2.0.0           -o out/app_v2.bin

--confirm: initial image for the primary slot (written by the debugger; image_ok set, padded to the slot size).
--pad    : image for the secondary slot written by the debugger; trailer magic set = test boot requested.
(none)   : image sent over TFTP/HTTP; the app writes it and calls boot_set_pending (Phase 3).
The private key lives outside the repo; override with --key or the OTA_SIGN_KEY environment variable.
"""
import argparse
import os
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IMGTOOL = os.path.join(ROOT, "boot", "rx", "mcu-tools", "MCUboot", "scripts", "imgtool.py")
DEFAULT_KEY = os.environ.get("OTA_SIGN_KEY", "D:/workspace/rx74m/fsp/ota_keys/rx74m_ota_ecdsa_p256.pem")
DEFAULT_GCC_BIN = "D:/Renesas/GNURX/GCC_fo_ Renesas_RX_14.2.0.202607-GNURX-ELF/rx-elf/rx-elf/bin"

# Must match solution/solution.xml (raPartitions) and boot/configuration.xml (MCUboot).
SLOT_BASE = 0xFFF10000
HEADER_SIZE = 0x200
SLOT_SIZE = 0x70000
SECTOR_SIZE = 0x8000
ALIGN = 32  # MRAM programming unit = MCUBOOT_BOOT_MAX_ALIGN


def tool(name):
    path = shutil.which(name) or os.path.join(DEFAULT_GCC_BIN, name + ".exe")
    if not os.path.exists(path) and not shutil.which(name):
        sys.exit("not found: " + name)
    return path


def load_range(elf):
    """Return (lowest, end) LMA of the loadable sections; the app must start right after the image header."""
    out = subprocess.run([tool("rx-elf-objdump"), "-h", elf], check=True, capture_output=True, text=True).stdout
    lines = out.splitlines()
    lo, hi = None, None
    for i, line in enumerate(lines):
        f = line.split()
        if len(f) >= 6 and f[0].isdigit() and i + 1 < len(lines) and "LOAD" in lines[i + 1]:
            size, lma = int(f[2], 16), int(f[4], 16)
            if size == 0:
                continue
            lo = lma if lo is None else min(lo, lma)
            hi = lma + size if hi is None else max(hi, lma + size)
    return lo, hi


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("elf")
    ap.add_argument("--version", required=True, help="e.g. 1.0.0 or 1.0.0+5")
    ap.add_argument("-o", "--out", required=True)
    ap.add_argument("--key", default=DEFAULT_KEY)
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument("--confirm", action="store_true")
    mode.add_argument("--pad", action="store_true")
    a = ap.parse_args()

    if not os.path.exists(a.key):
        sys.exit("signing key not found: " + a.key)

    lo, hi = load_range(a.elf)
    if lo != SLOT_BASE + HEADER_SIZE:
        sys.exit("ELF starts at 0x%08X, expected 0x%08X (is it a bootloaded app build?)" % (lo or 0, SLOT_BASE + HEADER_SIZE))
    if hi > SLOT_BASE + SLOT_SIZE:
        sys.exit("ELF ends at 0x%08X, beyond the slot end 0x%08X" % (hi, SLOT_BASE + SLOT_SIZE))

    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        raw = os.path.join(tmp, "app.bin")
        subprocess.run([tool("rx-elf-objcopy"), "-O", "binary", a.elf, raw], check=True)
        if os.path.getsize(raw) != hi - lo:
            sys.exit("objcopy size %d != load range %d" % (os.path.getsize(raw), hi - lo))

        cmd = [sys.executable, IMGTOOL, "sign", "-k", a.key,
               "--align", str(ALIGN), "--max-align", str(ALIGN),
               "--header-size", hex(HEADER_SIZE), "--pad-header",
               "--slot-size", hex(SLOT_SIZE), "--max-sectors", str(SLOT_SIZE // SECTOR_SIZE),
               "--version", a.version]
        if a.confirm:
            cmd.append("--confirm")
        elif a.pad:
            cmd.append("--pad")
        subprocess.run(cmd + [raw, a.out], check=True)

    subprocess.run([sys.executable, IMGTOOL, "verify", "-k", a.key, a.out], check=True)
    print("signed %s (%d bytes, image 0x%08X-0x%08X)" % (a.out, os.path.getsize(a.out), lo, hi))


if __name__ == "__main__":
    main()
