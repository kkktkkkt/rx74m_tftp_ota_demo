#include "app_fs.h"
#include <string.h>
#include "hal_data.h"
#include "app_config.h"
#include "app_log.h"

/* common_data.c で定義されているがヘッダに宣言がないため */
extern const rm_littlefs_spi_flash_cfg_t g_rm_littlefs0_ext_cfg;

/* 生成の cache_size(64) と一致させる。fs_init で照合する */
#define FS_FILE_CACHE_SIZE    (64U)

/* ポート層は p_cfg を、lfs は lfs_config を保持し続けるので static 寿命が必要 */
static struct lfs_config           s_lfs_cfg;
static rm_littlefs_spi_flash_cfg_t s_ext_cfg;
static rm_littlefs_cfg_t           s_cfg;

static uint8_t                      s_file_cache[FS_FILE_CACHE_SIZE];
static const struct lfs_file_config s_file_cfg = {.buffer = s_file_cache};
static bool s_file_busy;

/* 生成の lookahead は 16B（128 ブロック分）で、FS 全体（4096 ブロック）の 1/32 しか見ない。満杯に近いと空きを探すたびに
 * FS 全体を何度もたどり、十数秒戻らない（T12）。全ブロック分（1 ビット/ブロック）にして 1 回で済ませる。書式は変わらない */
#define FS_LOOKAHEAD_SIZE    (APP_FS_SIZE / 4096U / 8U)
static uint32_t s_lookahead[FS_LOOKAHEAD_SIZE / sizeof(uint32_t)];

/* FSP の MX25L プリセットは Address MSB Mask を 0x80 に固定している（GUI にも出ない）。3 バイトアドレスでは bit23 が
 * 消され、8MiB より後ろが先頭に重なって FS を壊す。生成物は変えず、XSPI の設定を複製してマスクを外して開く */
#define FS_XSPI_CMD_SET_MAX    (4U)
static xspi_controller_command_set_t  s_xspi_cmd_set[FS_XSPI_CMD_SET_MAX];
static xspi_controller_table_t        s_xspi_cmd_table;
static xspi_controller_extended_cfg_t s_xspi_ext;
static spi_flash_cfg_t                s_xspi_cfg;
static spi_flash_instance_t           s_xspi;

static bool fs_xspi_unmask (void)
{
    s_xspi_ext = *(xspi_controller_extended_cfg_t const *) g_xspi0_cfg.p_extend;
    xspi_controller_table_t const * p_tbl = s_xspi_ext.p_xspi_command_set;
    if ((NULL == p_tbl) || (p_tbl->length > FS_XSPI_CMD_SET_MAX))
    {
        log_printf("fs: unexpected XSPI command set table\n");

        return false;
    }

    memcpy(s_xspi_cmd_set, p_tbl->p_table, p_tbl->length * sizeof(s_xspi_cmd_set[0]));
    for (uint32_t i = 0U; i < p_tbl->length; i++)
    {
        if (SPI_FLASH_ADDRESS_BYTES_3 == s_xspi_cmd_set[i].address_bytes)
        {
            s_xspi_cmd_set[i].address_msb_mask = 0x00U;
        }
    }

    s_xspi_cmd_table.p_table      = s_xspi_cmd_set;
    s_xspi_cmd_table.length       = p_tbl->length;
    s_xspi_ext.p_xspi_command_set = &s_xspi_cmd_table;
    s_xspi_cfg                    = g_xspi0_cfg;
    s_xspi_cfg.p_extend           = &s_xspi_ext;
    s_xspi                        = g_xspi0;
    s_xspi.p_cfg                  = &s_xspi_cfg;

    return true;
}

bool fs_init (void)
{
    s_lfs_cfg             = g_rm_littlefs0_lfs_cfg;
    s_lfs_cfg.block_count      = APP_FS_SIZE / s_lfs_cfg.block_size;
    s_lfs_cfg.lookahead_size   = sizeof(s_lookahead);
    s_lfs_cfg.lookahead_buffer = s_lookahead;

    s_ext_cfg                = g_rm_littlefs0_ext_cfg;
    s_ext_cfg.address_offset = APP_FS_OFFSET;
    s_ext_cfg.size           = APP_FS_SIZE;
    s_ext_cfg.p_lower_lvl    = &s_xspi;

    s_cfg.p_lfs_cfg = &s_lfs_cfg;
    s_cfg.p_extend  = &s_ext_cfg;

    /* FSP 側の設定変更で範囲や静的キャッシュの大きさがずれたまま動かないため */
    if ((0U != (APP_FS_SIZE % s_lfs_cfg.block_size)) || (sizeof(s_file_cache) != s_lfs_cfg.cache_size))
    {
        log_printf("fs config mismatch: block_size=%lu cache_size=%lu\n",
                   (unsigned long) s_lfs_cfg.block_size, (unsigned long) s_lfs_cfg.cache_size);

        return false;
    }

    if (!fs_xspi_unmask())
    {
        return false;
    }

    fsp_err_t err = RM_LITTLEFS_SPI_FLASH_Open(&g_rm_littlefs0_ctrl, &s_cfg);
    if (FSP_SUCCESS != err)
    {
        log_printf("RM_LITTLEFS_SPI_FLASH_Open failed err=%d\n", (int) err);

        return false;
    }

    uint32_t addr_top  = s_ext_cfg.base_address + s_ext_cfg.address_offset;
    uint32_t addr_last = addr_top + s_ext_cfg.size - 1U;
    bool     formatted = false;

    int lerr = lfs_mount(&g_rm_littlefs0_lfs, &s_lfs_cfg);
    if (LFS_ERR_OK != lerr)
    {
        log_printf("mount failed err=%d, formatting 0x%08lx-0x%08lx\n", lerr, (unsigned long) addr_top,
                   (unsigned long) addr_last);

        lerr = lfs_format(&g_rm_littlefs0_lfs, &s_lfs_cfg);
        if (LFS_ERR_OK != lerr)
        {
            log_printf("lfs_format failed err=%d\n", lerr);

            return false;
        }

        formatted = true;
        lerr      = lfs_mount(&g_rm_littlefs0_lfs, &s_lfs_cfg);
        if (LFS_ERR_OK != lerr)
        {
            log_printf("lfs_mount after format failed err=%d\n", lerr);

            return false;
        }
    }

    log_printf("fs 0x%08lx-0x%08lx block_size=%lu block_count=%lu used=%ld formatted=%s\n",
               (unsigned long) addr_top, (unsigned long) addr_last,
               (unsigned long) s_lfs_cfg.block_size, (unsigned long) s_lfs_cfg.block_count,
               (long) lfs_fs_size(&g_rm_littlefs0_lfs), formatted ? "yes" : "no");

    return true;
}

lfs_t * fs_lfs (void)
{
    return &g_rm_littlefs0_lfs;
}

int fs_file_open (lfs_file_t * f, const char * path, int flags)
{
    if (s_file_busy)
    {
        return LFS_ERR_NOMEM;
    }

    int err = lfs_file_opencfg(&g_rm_littlefs0_lfs, f, path, flags, &s_file_cfg);
    if (LFS_ERR_OK == err)
    {
        s_file_busy = true;
    }

    return err;
}

int fs_file_close (lfs_file_t * f)
{
    /* lfs_file_close は失敗時もファイルをリストから外すので、結果によらず下ろす */
    s_file_busy = false;

    return lfs_file_close(&g_rm_littlefs0_lfs, f);
}
