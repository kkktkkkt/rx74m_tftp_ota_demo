/* generated HAL header file - do not edit */
#ifndef HAL_DATA_H_
#define HAL_DATA_H_
#include <stdint.h>
#include "bsp_api.h"
#include "common_data.h"
#include "bootutil/bootutil.h"
#include "r_sci_b_uart.h"
            #include "r_uart_api.h"
FSP_HEADER
void mcuboot_image_utilities_quick_setup();
/** UART on SCI Instance. */
            extern const uart_instance_t      g_uart_log;

            /** Access the UART instance using these structures when calling API functions directly (::p_api is not used). */
            extern sci_b_uart_instance_ctrl_t     g_uart_log_ctrl;
            extern const uart_cfg_t g_uart_log_cfg;
            extern const sci_b_uart_extended_cfg_t g_uart_log_cfg_extend;

            #ifndef log_uart_cb
            void log_uart_cb(uart_callback_args_t * p_args);
            #endif
void hal_entry(void);
void g_hal_init(void);
FSP_FOOTER
#endif /* HAL_DATA_H_ */
