#include "hal_data.h"
#include "app_led.h"

/* board_leds.c で定義されているがヘッダに宣言がないため */
extern const bsp_leds_t g_bsp_leds;

static bool s_led_on[LED_RED + 1];

void led_set (led_t led, bool on)
{
    if ((uint32_t) led >= g_bsp_leds.led_count)
    {
        return;
    }

    R_BSP_PinAccessEnable();
    R_BSP_PinWrite((bsp_io_port_pin_t) g_bsp_leds.p_leds[led], on ? BSP_IO_LEVEL_HIGH : BSP_IO_LEVEL_LOW);
    R_BSP_PinAccessDisable();
    s_led_on[led] = on;
}

void led_toggle (led_t led)
{
    led_set(led, !s_led_on[led]);
}
