#include "hal_data.h"
#include "bootutil/bootutil.h"
#include "bootutil/image.h"
#include "flash_map_backend/flash_map_backend.h"
#include "sysflash/sysflash.h"
#include "app_config.h"
#include "app_log.h"
#include "app_ota.h"

extern void * const gp_mcuboot_flash_ctrl;

/* 確定が要るか（テスト起動中か）。起動時に決まる */
static bool     s_need_confirm;
static uint32_t s_boot_ms;

/* RX FSP 1.0.0 の flash_map.c は len/32KB を R_MRAM_Erase に渡すが、R_MRAM_Erase は 32B 単位で数える（RA FSP v6.3.0 で修正済み）。
 * リンカの --wrap=flash_area_erase でこの関数に差し替える。boot/src/hal_entry.c にも同じものがある。RX FSP が直ったら外す */
int __wrap_flash_area_erase(const struct flash_area * area, uint32_t off, uint32_t len);
int __wrap_flash_area_erase (const struct flash_area * area, uint32_t off, uint32_t len)
{
    if (((uint64_t) off + len) > area->fa_size)
    {
        return -1;
    }

    FSP_CRITICAL_SECTION_DEFINE;
    FSP_CRITICAL_SECTION_ENTER;
    fsp_err_t err = R_MRAM_Erase(gp_mcuboot_flash_ctrl, area->fa_off + off, len / BSP_FEATURE_MRAM_PROGRAMMING_SIZE_BYTES);
    FSP_CRITICAL_SECTION_EXIT;

    return (FSP_SUCCESS == err) ? 0 : -1;
}

void ota_boot_report (void)
{
    log_printf("reset RSTSR0=0x%02x RSTSR1=0x%08lx RSTSR2=0x%02x\n",
               (unsigned) R_SYSTEM->RSTSR0,
               (unsigned long) R_SYSTEM->RSTSR1,
               (unsigned) R_SYSTEM->RSTSR2);

    /* ブートローダ経由の起動でクロックが単体起動と同じかを見るため */
    log_printf("clk SCKSCR=%u SCKDIVCR=0x%08lx SCKDIVCR2=0x%04x PLLCCR=0x%04x PLLCCR2=0x%04x XSPICKCR=0x%02x XSPICKDIVCR=%u MRCFREQ=%lu MREFREQ=%lu core=%lu\n",
               (unsigned) R_SYSTEM->SCKSCR, (unsigned long) R_SYSTEM->SCKDIVCR, (unsigned) R_SYSTEM->SCKDIVCR2,
               (unsigned) R_SYSTEM->PLLCCR, (unsigned) R_SYSTEM->PLLCCR2,
               (unsigned) R_SYSTEM->XSPICKCR, (unsigned) R_SYSTEM->XSPICKDIVCR,
               (unsigned long) R_MRAM->MRCFREQ, (unsigned long) R_MRAM->MREFREQ, (unsigned long) SystemCoreClock);

    const struct flash_area * fap;
    if (0 != flash_area_open((uint8_t) FLASH_AREA_IMAGE_PRIMARY(0), &fap))
    {
        log_printf("ota: primary open failed\n");

        return;
    }

    struct image_header     hdr;
    struct boot_swap_state  st;
    int rc_hdr = flash_area_read(fap, 0U, &hdr, sizeof(hdr));
    int rc_st  = boot_read_swap_state(fap, &st);
    flash_area_close(fap);

    if ((0 == rc_hdr) && (IMAGE_MAGIC == hdr.ih_magic))
    {
        log_printf("fw version %u.%u.%u+%lu\n",
                   (unsigned) hdr.ih_ver.iv_major,
                   (unsigned) hdr.ih_ver.iv_minor,
                   (unsigned) hdr.ih_ver.iv_revision,
                   (unsigned long) hdr.ih_ver.iv_build_num);
    }
    else
    {
        log_printf("fw version unknown (no image header)\n");
    }

    if (0 == rc_st)
    {
        /* magic/copy_done/image_ok は BOOT_MAGIC_* / BOOT_FLAG_*（1=SET/GOOD, 3=UNSET） */
        s_need_confirm = (BOOT_FLAG_SET != st.image_ok);
        log_printf("ota: primary magic=%u copy_done=%u image_ok=%u -> %s\n",
                   (unsigned) st.magic, (unsigned) st.copy_done, (unsigned) st.image_ok,
                   s_need_confirm ? "test boot, confirm pending" : "confirmed");
    }
    else
    {
        log_printf("ota: primary trailer read failed rc=%d\n", rc_st);
    }
}

void ota_confirm_poll (bool healthy, uint32_t now_ms)
{
    if (!s_need_confirm)
    {
        return;
    }

    if (0U == s_boot_ms)
    {
        s_boot_ms = (0U == now_ms) ? 1U : now_ms;
    }

    if (!healthy || ((now_ms - s_boot_ms) < APP_OTA_CONFIRM_DELAY_MS))
    {
        return;
    }

    s_need_confirm = false;
    int rc = boot_set_confirmed();
    log_printf("ota: confirm %s (rc=%d)\n", (0 == rc) ? "OK" : "FAILED", rc);
}
