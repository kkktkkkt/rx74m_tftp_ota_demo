#ifndef APP_OTA_H
#define APP_OTA_H

#include <stdbool.h>
#include <stdint.h>

/* 起動時に一度呼ぶ。リセット要因、主面イメージの版と状態を UART に出す */
void ota_boot_report(void);

/* メインループから呼ぶ。テスト起動中で healthy が続き、起動から APP_OTA_CONFIRM_DELAY_MS 経ったら確定する */
void ota_confirm_poll(bool healthy, uint32_t now_ms);

#endif /* APP_OTA_H */
