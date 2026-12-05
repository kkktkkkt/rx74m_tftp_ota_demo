#include <stdarg.h>
#include <stdio.h>
#include "hal_data.h"
#include "app_log.h"

/* 115200bps 8N1 は1バイト約87us。その約4倍を10us刻みで待つ */
#define LOG_WAIT_STEP_US           (10U)
#define LOG_WAIT_STEPS_PER_BYTE    (35U)
#define LOG_WAIT_STEPS_MIN         (100U)

static volatile bool s_tx_done;

void log_uart_cb (uart_callback_args_t * p_args)
{
    if (UART_EVENT_TX_COMPLETE == p_args->event)
    {
        s_tx_done = true;
    }
}

fsp_err_t log_init (void)
{
    return R_SCI_B_UART_Open(&g_uart_log_ctrl, &g_uart_log_cfg);
}

void log_printf (const char * fmt, ...)
{
    static char buf[256];
    static char tx[256];
    va_list     ap;

    va_start(ap, fmt);
    (void) vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);

    /* "\n" -> "\r\n"。tx に収まらない分は切り詰める */
    uint32_t n = 0U;
    for (const char * p = buf; ('\0' != *p) && (n < (sizeof(tx) - 1U)); p++)
    {
        if ('\n' == *p)
        {
            tx[n++] = '\r';
        }
        tx[n++] = *p;
    }

    if (0U == n)
    {
        return;
    }

    s_tx_done = false;
    if (FSP_SUCCESS != R_SCI_B_UART_Write(&g_uart_log_ctrl, (uint8_t const *) tx, n))
    {
        return;
    }

    /* 送信完了割り込みが来なくても固まらないよう上限付きで待つ */
    for (uint32_t i = (n * LOG_WAIT_STEPS_PER_BYTE) + LOG_WAIT_STEPS_MIN; (!s_tx_done) && (i > 0U); i--)
    {
        R_BSP_SoftwareDelay(LOG_WAIT_STEP_US, BSP_DELAY_UNITS_MICROSECONDS);
    }
}
