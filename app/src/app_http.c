/* ブラウザからの更新（Phase 4）。FSP の GUI で lwIP の TCP と HTTP Server（Support POST、Custom Files、
 * Dynamic Headers を Enabled）を追加すると有効になる。それまでは LWIP_TCP=0 なので中身はコンパイルされない */
#include "lwip/opt.h"
#include "app_http.h"

#if LWIP_TCP

 #include <stdio.h>
 #include <string.h>
 #include "lwip/apps/fs.h"
 #include "lwip/apps/httpd.h"
 #include "lwip/pbuf.h"
 #include "app_log.h"
 #include "app_ota.h"

 #define HTTP_UPDATE_URI    "/update"
 #define HTTP_RESULT_URI    "/result.txt"
 #define HTTP_VERSION_URI   "/version.txt"

/* 更新ページ。FW に内蔵する（LittleFS に依存しない）。ファイルを生の body で POST する（multipart は使わない） */
static const char s_page[] =
    "<!DOCTYPE html><html><head><meta charset=\"utf-8\"><title>EK-RX74M FW update</title></head><body>"
    "<h1>FW update</h1>"
    "<p>Current FW: <b id=\"v\">...</b></p>"
    "<p><input type=\"file\" id=\"f\"> <button id=\"b\">Send</button></p>"
    "<p><progress id=\"p\" max=\"100\" value=\"0\"></progress> <span id=\"s\"></span></p>"
    "<script>"
    "function ver(){fetch('" HTTP_VERSION_URI "',{cache:'no-store'}).then(r=>r.text()).then(t=>{v.textContent=t;})"
    ".catch(()=>{v.textContent='(rebooting)';});}"
    "ver();setInterval(ver,2000);"
    "b.onclick=function(){if(!f.files.length)return;var x=new XMLHttpRequest();x.open('POST','" HTTP_UPDATE_URI "');"
    "x.setRequestHeader('Content-Type','application/octet-stream');"
    "x.upload.onprogress=function(e){if(e.lengthComputable)p.value=e.loaded*100/e.total;};"
    "x.onload=function(){s.textContent=x.responseText;};x.onerror=function(){s.textContent='network error';};"
    "s.textContent='sending...';x.send(f.files[0]);};"
    "</script></body></html>";

/* 本文は送り終わるまで参照されるので、要求ごとに別のバッファを使う */
static char s_result[96];
static char s_ver[64];

/* POST を受けている接続。NULL なら受けていない。HTTP が副面の書き込みを持っている印も兼ねる */
static void *       s_conn;
static const char * s_err;
static int          s_len;
static int          s_got;

static void set_response (char * response_uri, u16_t response_uri_len, const char * err)
{
    if (NULL == err)
    {
        (void) snprintf(s_result, sizeof(s_result), "OK %d bytes, rebooting to test the new FW", s_got);
    }
    else
    {
        (void) snprintf(s_result, sizeof(s_result), "NG %s", err);
    }

    (void) snprintf(response_uri, response_uri_len, "%s", HTTP_RESULT_URI);
}

err_t httpd_post_begin (void       * connection,
                        const char * uri,
                        const char * http_request,
                        u16_t        http_request_len,
                        int          content_len,
                        char       * response_uri,
                        u16_t        response_uri_len,
                        u8_t       * post_auto_wnd)
{
    LWIP_UNUSED_ARG(http_request);
    LWIP_UNUSED_ARG(http_request_len);
    *post_auto_wnd = 1U;

    if (0 != strcmp(uri, HTTP_UPDATE_URI))
    {
        return ERR_VAL;
    }

    /* httpd は接続が切れても POST の終わりを知らせないので、前の POST が残っていたらここで片付ける */
    if (NULL != s_conn)
    {
        log_printf("http: previous POST left open, aborted\n");
        ota_abort();
        s_conn = NULL;
    }

    s_len = content_len;
    s_got = 0;
    s_err = (content_len <= 0) ? "no Content-Length" : ota_begin();
    if (NULL != s_err)
    {
        log_printf("http reject POST %s (%s)\n", uri, s_err);
        set_response(response_uri, response_uri_len, s_err);

        return ERR_VAL;
    }

    s_conn = connection;
    log_printf("http POST %s %d bytes start\n", uri, content_len);

    return ERR_OK;
}

err_t httpd_post_receive_data (void * connection, struct pbuf * p)
{
    /* 失敗のあとも最後まで受け取り、結果は finished でまとめて返す */
    if ((connection == s_conn) && (NULL == s_err))
    {
        for (struct pbuf * q = p; (NULL != q) && (NULL == s_err); q = q->next)
        {
            s_err = ota_write(q->payload, q->len);
        }

        s_got += p->tot_len;
    }

    pbuf_free(p);

    return ERR_OK;
}

void httpd_post_finished (void * connection, char * response_uri, u16_t response_uri_len)
{
    if (connection != s_conn)
    {
        return;
    }

    s_conn = NULL;
    if ((NULL == s_err) && (s_got != s_len))
    {
        s_err = "incomplete body";
    }

    if (NULL == s_err)
    {
        s_err = ota_finish();          /* 成功ならテスト起動を予約し、少し後にリセットする */
    }
    else
    {
        ota_abort();
    }

    log_printf("http POST %d bytes %s%s\n", s_got, (NULL == s_err) ? "OK" : "NG ", (NULL == s_err) ? "" : s_err);
    set_response(response_uri, response_uri_len, s_err);
}

int fs_open_custom (struct fs_file * file, const char * name)
{
    const char * data;
    if ((0 == strcmp(name, "/")) || (0 == strcmp(name, "/index.html")))
    {
        data = s_page;
    }
    else if (0 == strcmp(name, HTTP_VERSION_URI))
    {
        (void) snprintf(s_ver, sizeof(s_ver), "%s (%s)", ota_version(), ota_confirmed() ? "confirmed" : "test boot");
        data = s_ver;
    }
    else if (0 == strcmp(name, HTTP_RESULT_URI))
    {
        data = s_result;
    }
    else
    {
        return 0;
    }

    (void) memset(file, 0, sizeof(*file));
    file->data  = data;
    file->len   = (int) strlen(data);
    file->index = file->len;

    return 1;
}

void fs_close_custom (struct fs_file * file)
{
    LWIP_UNUSED_ARG(file);
}

bool http_server_start (void)
{
    httpd_init();
    log_printf("http server started (tcp 80)\n");

    return true;
}

#else

bool http_server_start (void)
{
    return true;
}

#endif
