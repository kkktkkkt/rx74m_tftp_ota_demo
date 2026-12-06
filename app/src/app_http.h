#ifndef APP_HTTP_H
#define APP_HTTP_H

#include <stdbool.h>

/* 更新ページの HTTP サーバ（lwIP httpd、TCP 80）を開始する。net_init の後に呼ぶ。
 * lwIP の TCP が無効（LWIP_TCP=0）のビルドでは何もせず true を返す */
bool http_server_start(void);

#endif /* APP_HTTP_H */
