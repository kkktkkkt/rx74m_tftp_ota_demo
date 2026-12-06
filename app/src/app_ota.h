#ifndef APP_OTA_H
#define APP_OTA_H

#include <stdbool.h>
#include <stdint.h>

/* 起動時に一度呼ぶ。リセット要因、主面イメージの版と状態を UART に出す */
void ota_boot_report(void);

/* メインループから呼ぶ。テスト起動中で healthy が続き、起動から APP_OTA_CONFIRM_DELAY_MS 経ったら確定する */
void ota_confirm_poll(bool healthy, uint32_t now_ms);

/* 主面の FW の版（"1.2.0+0"）と、確定済みか。更新ページに出す */
const char * ota_version(void);
bool         ota_confirmed(void);

/* 副面への更新の書き込み（TFTP / HTTP 共通）。戻り値は NULL なら成功、それ以外は失敗の理由。
 * begin → write を何回か → finish（成功ならテスト起動を予約し、少し後にリセットする）。途中でやめるときは abort */
const char * ota_begin(void);
const char * ota_write(const void * data, uint32_t len);
const char * ota_finish(void);
void         ota_abort(void);

/* メインループから呼ぶ。ota_finish が成功してから APP_OTA_RESET_DELAY_MS 後にソフトウェアリセットする */
void ota_reset_poll(uint32_t now_ms);

#endif /* APP_OTA_H */
