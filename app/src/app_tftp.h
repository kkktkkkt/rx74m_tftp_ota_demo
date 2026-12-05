#ifndef APP_TFTP_H
#define APP_TFTP_H

#include <stdbool.h>

/* 前回の転送の途中で電源が切れて残った一時ファイルを消す。fs_init 成功後にだけ呼ぶ（FS が使える印も兼ねる） */
void tftp_fs_cleanup(void);

/* lwIP の TFTP サーバ（UDP 69）を開始する。net_init の後に呼ぶ */
bool tftp_server_start(void);

#endif /* APP_TFTP_H */
