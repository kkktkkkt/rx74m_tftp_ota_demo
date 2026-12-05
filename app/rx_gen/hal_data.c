/* generated HAL source file - do not edit */
#include "hal_data.h"
void * const gp_mcuboot_flash_ctrl = &g_mram0_ctrl;
flash_cfg_t const * const gp_mcuboot_flash_cfg = &g_mram0_cfg;
flash_instance_t const * const gp_mcuboot_flash_instance = &g_mram0;
sci_b_uart_instance_ctrl_t     g_uart_log_ctrl;

            sci_b_baud_setting_t               g_uart_log_baud_setting =
            {
                /* Baud rate calculated with 0.160% error. */ .baudrate_bits_u.baudrate_bits_b.abcse = 0, .baudrate_bits_u.baudrate_bits_b.abcs = 0, .baudrate_bits_u.baudrate_bits_b.bgdm = 1, .baudrate_bits_u.baudrate_bits_b.cks = 0, .baudrate_bits_u.baudrate_bits_b.brr = 64, .baudrate_bits_u.baudrate_bits_b.mddr = (uint8_t) 256, .baudrate_bits_u.baudrate_bits_b.brme = false
            };

            /** UART extended configuration for UARTonSCI HAL driver */
            const sci_b_uart_extended_cfg_t g_uart_log_cfg_extend =
            {
                .clock                = SCI_B_UART_CLOCK_INT,
                .rx_edge_start          = SCI_B_UART_START_BIT_FALLING_EDGE,
                .noise_cancel         = SCI_B_UART_NOISE_CANCELLATION_DISABLE,
                .rx_fifo_trigger        = SCI_B_UART_RX_FIFO_TRIGGER_MAX,
                .p_baud_setting         = &g_uart_log_baud_setting,
                .flow_control           = SCI_B_UART_FLOW_CONTROL_RTS,
                #if 0xFF != 0xFF
                .flow_control_pin       = BSP_IO_PORT_FF_PIN_0xFF,
                #else
                .flow_control_pin       = (bsp_io_port_pin_t) UINT16_MAX,
                #endif
                .rs485_setting          = {
                    .enable = SCI_B_UART_RS485_DISABLE,
                    .polarity = SCI_B_UART_RS485_DE_POLARITY_HIGH,
                    .assertion_time = 1,
                    .negation_time = 1,
                }
            };

            /** UART interface configuration */
            const uart_cfg_t g_uart_log_cfg =
            {
                .channel             = 12,
                .data_bits           = UART_DATA_BITS_8,
                .parity              = UART_PARITY_OFF,
                .stop_bits           = UART_STOP_BITS_1,
                .p_callback          = log_uart_cb,
                .p_context           = NULL,
                .p_extend            = &g_uart_log_cfg_extend,
                .p_transfer_tx       = NULL,
                .p_transfer_rx       = NULL,
                .rxi_ipl             = (2),
                .txi_ipl             = (2),
                .tei_ipl             = (2),
                .eri_ipl             = (2),
#if defined(VECTOR_NUMBER_RSCI12_RXI)
                .rxi_irq             = VECTOR_NUMBER_RSCI12_RXI,
#else
                .rxi_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_RSCI12_TXI)
                .txi_irq             = VECTOR_NUMBER_RSCI12_TXI,
#else
                .txi_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_RSCI12_TEI)
                .tei_irq             = VECTOR_NUMBER_RSCI12_TEI,
#else
                .tei_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_RSCI12_ERI)
                .eri_irq             = VECTOR_NUMBER_RSCI12_ERI,
#else
                .eri_irq             = FSP_INVALID_VECTOR,
#endif
            };

/* Instance structure to use this module. */
const uart_instance_t g_uart_log =
{
    .p_ctrl        = &g_uart_log_ctrl,
    .p_cfg         = &g_uart_log_cfg,
    .p_api         = &g_uart_on_sci_b
};
void g_hal_init(void) {
g_common_init();
}
