/* app_fs.h 内の lfs.h 警告抑止を効かせるため他のヘッダより先に置く */
#include "app_fs.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "lwip/apps/tftp_server.h"
#include "lwip/def.h"
#include "lwip/stats.h"
#include "lwip/sys.h"
#include "app_config.h"
#include "app_led.h"
#include "app_log.h"
#include "app_ota.h"
#include "app_tftp.h"

/* tftp.c の TFTP_MAX_PAYLOAD_SIZE は非公開なので同じ値を持つ。これ未満のブロックが最後 */
#define APP_TFTP_BLOCK_SIZE    (512)
#define APP_TFTP_TMP_NAME      ".tftp_tmp"

/* 同時に扱う接続は1つなので、ハンドルも静的に1つだけ持つ */
typedef struct
{
    lfs_file_t file;
    bool       in_use;
    bool       file_open;
    bool       write;
    bool       ota;                    /* firmware.bin への put。FS ではなく副面に書く */
    bool       committed;
    bool       eof;
    char       name[APP_TFTP_NAME_MAX + 1];
    uint32_t   bytes;
    uint32_t   start_ms;
    char       reason[64];             /* 空なら異常なし */
} tftp_handle_t;

static tftp_handle_t s_h;
static bool          s_fs_ready;

static void set_reason (tftp_handle_t * h, const char * fmt, ...) __attribute__((format(printf, 2, 3)));

static void set_reason (tftp_handle_t * h, const char * fmt, ...)
{
    /* 最初の原因を残す（後続のエラーはその結果なので） */
    if ('\0' != h->reason[0])
    {
        return;
    }

    va_list ap;
    va_start(ap, fmt);
    (void) vsnprintf(h->reason, sizeof(h->reason), fmt, ap);
    va_end(ap);
}

/* strcasecmp は -std=c99 では宣言されない環境があるため自前で比べる */
static bool mode_is_octet (const char * mode)
{
    static const char octet[] = "octet";

    /* 終端の NUL まで比べるので、長さ違いもここで弾ける */
    for (size_t i = 0U; i < sizeof(octet); i++)
    {
        if (tolower((unsigned char) mode[i]) != (int) octet[i])
        {
            return false;
        }
    }

    return true;
}

static bool is_ota_name (const char * fname)
{
    return 0 == strcmp(fname, APP_OTA_TFTP_NAME);
}

static const char * check_request (const char * fname, const char * mode, bool write)
{
    size_t len = strlen(fname);

    /* 階層なし。先頭 '.' は "." ".." と一時ファイル名を守るため */
    if ((0U == len) || (len > (size_t) APP_TFTP_NAME_MAX) || (NULL != strchr(fname, '/')) ||
        (NULL != strchr(fname, '\\')) || ('.' == fname[0]))
    {
        return "bad name";
    }

    if (!mode_is_octet(mode))
    {
        return "bad mode";
    }

    /* 更新用の名前は読み出せない（FS に同名があっても返さない） */
    if (is_ota_name(fname) && !write)
    {
        return "write only";
    }

    /* 更新は FS を使わないので、FS が使えなくても受け付ける */
    if (!s_fs_ready && !is_ota_name(fname))
    {
        return "fs not ready";
    }

    /* tftp.c も2つ目を断るが、ハンドルが1つしかないのでここでも守る */
    if (s_h.in_use)
    {
        return "busy";
    }

    return NULL;
}

static void log_mem (void)
{
#if LWIP_STATS && MEM_STATS && MEMP_STATS
    log_printf("mem used=%u max=%u pbuf_pool max=%u/%u\n", (unsigned) lwip_stats.mem.used,
               (unsigned) lwip_stats.mem.max, (unsigned) lwip_stats.memp[MEMP_PBUF_POOL]->max,
               (unsigned) lwip_stats.memp[MEMP_PBUF_POOL]->avail);
#endif
}

static void * tftp_open (const char * fname, const char * mode, u8_t write)
{
    const char * op  = (0U != write) ? "put" : "get";
    const char * bad = check_request(fname, mode, 0U != write);
    if (NULL != bad)
    {
        log_printf("tftp reject %s '%s' (%s)\n", op, fname, bad);

        return NULL;
    }

    tftp_handle_t * h = &s_h;
    (void) memset(h, 0, sizeof(*h));

    if ((0U != write) && is_ota_name(fname))
    {
        bad = ota_begin();
        if (NULL != bad)
        {
            log_printf("tftp reject %s '%s' (ota: %s)\n", op, fname, bad);

            return NULL;
        }

        h->ota = true;
    }
    else
    {
        /* 書き込みは一時ファイルに溜め、最後のブロックで rename して置き換える（途中で切れてももとのファイルを壊さない） */
        int err = (0U != write) ?
                  fs_file_open(&h->file, APP_TFTP_TMP_NAME, LFS_O_WRONLY | LFS_O_CREAT | LFS_O_TRUNC) :
                  fs_file_open(&h->file, fname, LFS_O_RDONLY);
        if (LFS_ERR_OK != err)
        {
            log_printf("tftp reject %s '%s' (lfs err=%d)\n", op, fname, err);

            return NULL;
        }

        h->file_open = true;
    }

    h->in_use    = true;
    h->write     = (0U != write);
    (void) strcpy(h->name, fname);     /* 長さは check_request で確認済み */
    h->start_ms = sys_now();

    led_set(LED_GREEN, true);
    log_printf("tftp %s '%s' start\n", op, fname);

    return h;
}

static void tftp_close (void * handle)
{
    tftp_handle_t * h = (tftp_handle_t *) handle;

    if (h->file_open)
    {
        h->file_open = false;
        (void) fs_file_close(&h->file);
    }

    if (h->ota && !h->committed)
    {
        ota_abort();
    }
    else if (h->write && !h->committed)
    {
        /* 中断・タイムアウト・書き込みエラー。もとのファイルは残し、一時ファイルだけ消す */
        int err = lfs_remove(fs_lfs(), APP_TFTP_TMP_NAME);
        if ((LFS_ERR_OK != err) && (LFS_ERR_NOENT != err))
        {
            log_printf("tftp: remove " APP_TFTP_TMP_NAME " err=%d\n", err);
        }
    }

    /* 読み出しは close に成否が渡らないため、EOF まで送れて異常の記録がなければ成功とみなす */
    bool ok = h->write ? h->committed : (h->eof && ('\0' == h->reason[0]));
    if (!ok)
    {
        /* 上流が理由なしで close するのはタイムアウトだけ */
        set_reason(h, "timeout");
    }

    uint32_t ms = sys_now() - h->start_ms;
    if (ok)
    {
        log_printf("tftp %s '%s' %lu bytes %lu ms OK\n", h->write ? "put" : "get", h->name,
                   (unsigned long) h->bytes, (unsigned long) ms);
    }
    else
    {
        log_printf("tftp %s '%s' %lu bytes %lu ms NG (%s)\n", h->write ? "put" : "get", h->name,
                   (unsigned long) h->bytes, (unsigned long) ms, h->reason);
    }

    led_set(LED_GREEN, false);

    /* 起動失敗時は転送自体が始まらない（FS/ネット/サーバ未起動）ので、ここで赤を消しても起動失敗の表示は消えない */
    led_set(LED_RED, !ok);
    log_mem();

    h->in_use = false;
}

static int tftp_read (void * handle, void * buf, int bytes)
{
    tftp_handle_t * h = (tftp_handle_t *) handle;

    lfs_ssize_t n = lfs_file_read(fs_lfs(), &h->file, buf, (lfs_size_t) bytes);
    if (n < 0)
    {
        set_reason(h, "read err=%ld", (long) n);

        return (int) n;
    }

    h->bytes += (uint32_t) n;
    h->eof    = (n < (lfs_ssize_t) bytes);

    return (int) n;
}

static int ota_put (tftp_handle_t * h, struct pbuf * p)
{
    const char * err = NULL;
    for (struct pbuf * q = p; (NULL != q) && (NULL == err); q = q->next)
    {
        err = ota_write(q->payload, q->len);
    }

    h->bytes += p->tot_len;

    /* 最後のブロック。ACK を返す前に予約まで済ませる（リセットは ACK を送ったあと） */
    if ((NULL == err) && (p->tot_len < APP_TFTP_BLOCK_SIZE))
    {
        err = ota_finish();
        h->committed = (NULL == err);
    }

    if (NULL != err)
    {
        set_reason(h, "ota: %s", err);

        return -1;
    }

    return 0;
}

static int tftp_write (void * handle, struct pbuf * p)
{
    tftp_handle_t * h = (tftp_handle_t *) handle;

    if (h->ota)
    {
        return ota_put(h, p);
    }

    for (struct pbuf * q = p; NULL != q; q = q->next)
    {
        lfs_ssize_t n = lfs_file_write(fs_lfs(), &h->file, q->payload, (lfs_size_t) q->len);
        if (n != (lfs_ssize_t) q->len)
        {
            set_reason(h, "write err=%ld", (long) n);

            return -1;
        }

        h->bytes += (uint32_t) q->len;
    }

    if (p->tot_len < APP_TFTP_BLOCK_SIZE)
    {
        /* 最後のブロック。上流はこの戻り値を見てから最後の ACK を返すので、ここで確定させる */
        h->file_open = false;
        int err = fs_file_close(&h->file);
        if (LFS_ERR_OK != err)
        {
            set_reason(h, "close err=%d", err);

            return -1;
        }

        /* 同名があれば置き換わる。LittleFS の rename はアトミック */
        err = lfs_rename(fs_lfs(), APP_TFTP_TMP_NAME, h->name);
        if (LFS_ERR_OK != err)
        {
            set_reason(h, "rename err=%d", err);

            return -1;
        }

        h->committed = true;
    }

    return 0;
}

static void tftp_error (void * handle, int err, const char * msg, int size)
{
    /* 上流はエラーコードをネットワークバイトオーダのまま渡してくる */
    set_reason((tftp_handle_t *) handle, "client error %u '%.*s'", (unsigned) lwip_ntohs((u16_t) err), size, msg);
}

/* 上流は error を NULL 確認せずに呼ぶので、全コールバックを登録する */
static const struct tftp_context s_ctx =
{
    .open  = tftp_open,
    .close = tftp_close,
    .read  = tftp_read,
    .write = tftp_write,
    .error = tftp_error,
};

void tftp_fs_cleanup (void)
{
    s_fs_ready = true;

    int err = lfs_remove(fs_lfs(), APP_TFTP_TMP_NAME);
    if (LFS_ERR_OK == err)
    {
        log_printf("tftp: removed leftover " APP_TFTP_TMP_NAME "\n");
    }
    else if (LFS_ERR_NOENT != err)
    {
        log_printf("tftp: remove " APP_TFTP_TMP_NAME " err=%d\n", err);
    }
}

bool tftp_server_start (void)
{
    err_t err = tftp_init_server(&s_ctx);
    if (ERR_OK != err)
    {
        log_printf("tftp_init_server failed err=%d\n", (int) err);

        return false;
    }

    log_printf("tftp server started (udp 69)\n");

    return true;
}
