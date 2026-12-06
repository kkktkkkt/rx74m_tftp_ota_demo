#include <stdio.h>
#include <string.h>
#include "hal_data.h"
#include "bootutil/bootutil.h"
#include "bootutil/image.h"
#include "flash_map_backend/flash_map_backend.h"
#include "sysflash/sysflash.h"
#include "app_config.h"
#include "app_log.h"
#include "app_ota.h"

extern void * const gp_mcuboot_flash_ctrl;

#define OTA_UNIT             (BSP_FEATURE_MRAM_PROGRAMMING_SIZE_BYTES)

/* shortcut: MCUboot のトレーラ（14 セクタで 1,504B）を覆う固定値。面のセクタ数を変えたら計算し直す */
#define OTA_TRAILER_BYTES    (0x800U)

#define OTA_SWRR_KEY         (0xA501U)

/* 確定が要るか（テスト起動中か）。起動時に決まる */
static bool     s_need_confirm;
static uint32_t s_boot_ms;

/* 書き込み中の副面。NULL なら書き込みをしていない */
static const struct flash_area * s_fap;
static uint32_t s_off;                       /* 副面に書き終えたバイト数 */
static uint32_t s_fill;                      /* s_unit に溜めたバイト数 */
static uint32_t s_unit[OTA_UNIT / sizeof(uint32_t)];   /* R_MRAM_Write に渡すので 4 バイト境界に置く */
static bool     s_reset_armed;
static uint32_t s_reset_ms;

/* 更新ページに出す版と状態。起動時に決まる */
static char s_version[48] = "unknown";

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

        if (IMAGE_MAGIC == hdr.ih_magic)
        {
            (void) snprintf(s_version, sizeof(s_version), "%u.%u.%u+%lu",
                            (unsigned) hdr.ih_ver.iv_major, (unsigned) hdr.ih_ver.iv_minor,
                            (unsigned) hdr.ih_ver.iv_revision, (unsigned long) hdr.ih_ver.iv_build_num);
        }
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

const char * ota_version (void)
{
    return s_version;
}

bool ota_confirmed (void)
{
    return !s_need_confirm;
}

const char * ota_begin (void)
{
    if ((NULL != s_fap) || s_reset_armed)
    {
        return "busy";
    }

    /* テスト起動中の副面には戻し先の旧 FW がある。上書きすると戻せなくなる */
    if (s_need_confirm)
    {
        return "confirm pending";
    }

    if (0 != flash_area_open((uint8_t) FLASH_AREA_IMAGE_SECONDARY(0), &s_fap))
    {
        s_fap = NULL;

        return "open failed";
    }

    s_off  = 0U;
    s_fill = 0U;

    /* 先にトレーラ（予約の magic）を消す。途中で止まっても MCUboot は副面を使わない。
     * イメージの部分は MRAM なので消さずに上書きする */
    if (0 != flash_area_erase(s_fap, s_fap->fa_size - OTA_TRAILER_BYTES, OTA_TRAILER_BYTES))
    {
        ota_abort();

        return "erase failed";
    }

    log_printf("ota: begin (secondary 0x%08lx)\n", (unsigned long) s_fap->fa_off);

    return NULL;
}

static const char * flush_unit (void)
{
    if ((s_off + OTA_UNIT) > (s_fap->fa_size - OTA_TRAILER_BYTES))
    {
        return "image too large";
    }

    if (0 != flash_area_write(s_fap, s_off, s_unit, OTA_UNIT))
    {
        return "write failed";
    }

    s_off += OTA_UNIT;
    s_fill = 0U;

    return NULL;
}

const char * ota_write (const void * data, uint32_t len)
{
    const uint8_t * p = (const uint8_t *) data;

    if (NULL == s_fap)
    {
        return "not started";
    }

    /* 32B 単位で書く。1 回の書き込みは割り込み禁止で最大約 81us */
    while (len > 0U)
    {
        uint32_t n = OTA_UNIT - s_fill;
        if (n > len)
        {
            n = len;
        }

        (void) memcpy((uint8_t *) s_unit + s_fill, p, n);
        s_fill += n;
        p      += n;
        len    -= n;

        if (OTA_UNIT == s_fill)
        {
            const char * err = flush_unit();
            if (NULL != err)
            {
                return err;
            }
        }
    }

    return NULL;
}

/* 受け取ったものが MCUboot のイメージとして最後まで揃っているか（署名は MCUboot が起動時に確かめる） */
static const char * check_image (void)
{
    struct image_header   hdr;
    struct image_tlv_info info;

    (void) flash_area_read(s_fap, 0U, &hdr, sizeof(hdr));
    if (IMAGE_MAGIC != hdr.ih_magic)
    {
        return "no image header";
    }

    uint32_t off = (uint32_t) hdr.ih_hdr_size + hdr.ih_img_size;
    if ((off + sizeof(info)) > s_off)
    {
        return "image truncated";
    }

    (void) flash_area_read(s_fap, off, &info, sizeof(info));
    if (IMAGE_TLV_PROT_INFO_MAGIC == info.it_magic)
    {
        off += info.it_tlv_tot;
        if ((off + sizeof(info)) > s_off)
        {
            return "image truncated";
        }

        (void) flash_area_read(s_fap, off, &info, sizeof(info));
    }

    if (IMAGE_TLV_INFO_MAGIC != info.it_magic)
    {
        return "no TLV";
    }

    if ((off + info.it_tlv_tot) > s_off)
    {
        return "image truncated";
    }

    log_printf("ota: image v%u.%u.%u+%lu %lu bytes\n",
               (unsigned) hdr.ih_ver.iv_major, (unsigned) hdr.ih_ver.iv_minor,
               (unsigned) hdr.ih_ver.iv_revision, (unsigned long) hdr.ih_ver.iv_build_num,
               (unsigned long) (off + info.it_tlv_tot));

    return NULL;
}

const char * ota_finish (void)
{
    if (NULL == s_fap)
    {
        return "not started";
    }

    const char * err = NULL;
    if (0U != s_fill)
    {
        /* 端数は 0xFF で埋める（書いていない MRAM と同じ値） */
        (void) memset((uint8_t *) s_unit + s_fill, 0xFF, OTA_UNIT - s_fill);
        err = flush_unit();
    }

    if (NULL == err)
    {
        err = check_image();
    }

    if ((NULL == err) && (0 != boot_set_pending(0)))
    {
        err = "set pending failed";
    }

    flash_area_close(s_fap);
    s_fap = NULL;

    if (NULL == err)
    {
        s_reset_armed = true;
        log_printf("ota: test boot requested, reset in %u ms\n", (unsigned) APP_OTA_RESET_DELAY_MS);
    }

    return err;
}

void ota_abort (void)
{
    if (NULL != s_fap)
    {
        flash_area_close(s_fap);
        s_fap = NULL;
        log_printf("ota: aborted at %lu bytes\n", (unsigned long) (s_off + s_fill));
    }
}

void ota_reset_poll (uint32_t now_ms)
{
    if (!s_reset_armed)
    {
        return;
    }

    if (0U == s_reset_ms)
    {
        s_reset_ms = (0U == now_ms) ? 1U : now_ms;
    }

    if ((now_ms - s_reset_ms) < APP_OTA_RESET_DELAY_MS)
    {
        return;
    }

    log_printf("ota: software reset\n");   /* log_printf は送信完了まで待つ */
    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_OM_LPC_BATT_SWR);
    R_SYSTEM->SWRR = OTA_SWRR_KEY;
    while (1)
    {
        ;
    }
}
