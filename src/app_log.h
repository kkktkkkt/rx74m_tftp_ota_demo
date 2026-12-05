#ifndef APP_LOG_H
#define APP_LOG_H

#include "bsp_api.h"

fsp_err_t log_init(void);

/* メインコンテキスト専用（割り込みから呼ばないこと）。送信完了までビジーウェイトする */
void log_printf(const char * fmt, ...) __attribute__((format(printf, 1, 2)));

#endif /* APP_LOG_H */
