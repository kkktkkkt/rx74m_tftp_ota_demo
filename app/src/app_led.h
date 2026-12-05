#ifndef APP_LED_H
#define APP_LED_H

#include <stdbool.h>

/* 青=起動完了ハートビート、緑=転送中、赤=エラー */
typedef enum
{
    LED_BLUE  = 0,
    LED_GREEN = 1,
    LED_RED   = 2
} led_t;

void led_set(led_t led, bool on);
void led_toggle(led_t led);

#endif /* APP_LED_H */
