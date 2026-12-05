#ifndef APP_NET_H
#define APP_NET_H

#include <stdbool.h>

/* lwIP コアを初期化し CMT0 1ms ティックを開始する。sys_now() はこの呼び出し以降に使える */
void net_core_init(void);

/* Ethernet・netif を初期化する。net_core_init の後に呼ぶ */
bool net_init(void);

/* メインループから呼ぶ。受信処理・lwIP タイマ・リンク状態の監視を行う */
void net_poll(void);

#endif /* APP_NET_H */
