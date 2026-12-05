#include "hal_data.h"
#include "bootutil/bootutil.h"
#include "flash_map_backend/flash_map_backend.h"

extern void * const gp_mcuboot_flash_ctrl;

/* RX FSP 1.0.0 の flash_map.c は len/32KB を R_MRAM_Erase に渡すが、R_MRAM_Erase は 32B 単位で数える（RA FSP v6.3.0 で修正済み）。
 * リンカの --wrap=flash_area_erase でこの関数に差し替える。app/src/app_ota.c にも同じものがある。RX FSP が直ったら外す */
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

void hal_entry (void)
{
    mbedtls_platform_context ctx = {0};
    struct boot_rsp          rsp;

    /* assert は Release で消えるので、呼び出しは外に出す */
    if ((0 == mbedtls_platform_setup(&ctx)) && (0 == boot_go(&rsp)))
    {
        RM_MCUBOOT_PORT_BootApp(&rsp);
    }

    /* 起動できるイメージが無い。WDT を入れるまではここで止める */
    while (1)
    {
        ;
    }
}
