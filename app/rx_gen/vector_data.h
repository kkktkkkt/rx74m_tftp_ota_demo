/* generated vector header file - do not edit */
        #ifndef VECTOR_DATA_H
        #define VECTOR_DATA_H
        #ifdef __cplusplus
        extern "C" {
        #endif
                /* Number of interrupts allocated */
        #ifndef VECTOR_DATA_IRQ_COUNT
        #define VECTOR_DATA_IRQ_COUNT    (8)
        #endif
        /* ISR prototypes */
        void sci_b_uart_tei_isr(void);
        void sci_b_uart_eri_isr(void);
        void layer3_switch_gwdi_isr(void);
        void layer3_switch_eaei_isr(void);
        void cmt_cm_int_isr(void);
        void sci_b_uart_rxi_isr(void);
        void sci_b_uart_txi_isr(void);


        /* Vector table allocations */
        #define VECTOR_NUMBER_CMT0_CMI ((IRQn_Type) 28) /* ID:28 CMT0 CMI (Compare match) */
        #define CMT0_CMI_IRQn          ((IRQn_Type) 28) /* ID:28 CMT0 CMI (Compare match) */
           #define VECTOR_NUMBER_RSCI12_TEI ((IRQn_Type) (6 << 8U | 105)) /* ID:105-6 GROUPAL1 RSCI12 TEI (Transmit end) */
           #define RSCI12_TEI_IRQn          ((IRQn_Type) (6 << 8U | 105)) /* ID:105-6 GROUPAL1 RSCI12 TEI (Transmit end) */
           #define VECTOR_NUMBER_RSCI12_ERI ((IRQn_Type) (7 << 8U | 105)) /* ID:105-7 GROUPAL1 RSCI12 ERI (Receive error) */
           #define RSCI12_ERI_IRQn          ((IRQn_Type) (7 << 8U | 105)) /* ID:105-7 GROUPAL1 RSCI12 ERI (Receive error) */
           #define VECTOR_NUMBER_ETHER_GWDI0 ((IRQn_Type) (12 << 8U | 108)) /* ID:108-12 GROUPAL4 ETHER GWDI0 (GWCA0 data interrupt 0) */
           #define ETHER_GWDI0_IRQn          ((IRQn_Type) (12 << 8U | 108)) /* ID:108-12 GROUPAL4 ETHER GWDI0 (GWCA0 data interrupt 0) */
           #define VECTOR_NUMBER_ETHER_EAEI0 ((IRQn_Type) (3 << 8U | 108)) /* ID:108-3 GROUPAL4 ETHER EAEI0 (ETHA0 error interrupt) */
           #define ETHER_EAEI0_IRQn          ((IRQn_Type) (3 << 8U | 108)) /* ID:108-3 GROUPAL4 ETHER EAEI0 (ETHA0 error interrupt) */
           #define VECTOR_NUMBER_ETHER_EAEI1 ((IRQn_Type) (4 << 8U | 108)) /* ID:108-4 GROUPAL4 ETHER EAEI1 (ETHA1 error interrupt) */
           #define ETHER_EAEI1_IRQn          ((IRQn_Type) (4 << 8U | 108)) /* ID:108-4 GROUPAL4 ETHER EAEI1 (ETHA1 error interrupt) */
        #define VECTOR_NUMBER_RSCI12_RXI ((IRQn_Type) 128) /* ID:X RSCI12 RXI (Receive data full) */
        #define RSCI12_RXI_IRQn          ((IRQn_Type) 128) /* ID:X RSCI12 RXI (Receive data full) */
        #define VECTOR_NUMBER_RSCI12_TXI ((IRQn_Type) 129) /* ID:X RSCI12 TXI (Transmit data empty) */
        #define RSCI12_TXI_IRQn          ((IRQn_Type) 129) /* ID:X RSCI12 TXI (Transmit data empty) */

        #define BSP_CFG_SELECTABLE_IRQ_CONFIGURATION_ENTRY_NUM            (2U)
        #define BSP_CFG_SELECTABLE_IRQ_BX_CONFIGURATION_ENTRY_START (0U)
        #define BSP_CFG_SELECTABLE_IRQ_BX_CONFIGURATION_ENTRY_NUM   (0U)
        #define BSP_CFG_SELECTABLE_IRQ_B_CONFIGURATION_ENTRY_START  (0U)
        #define BSP_CFG_SELECTABLE_IRQ_B_CONFIGURATION_ENTRY_NUM    (0U)
        #define BSP_CFG_SELECTABLE_IRQ_A_CONFIGURATION_ENTRY_START  (0U)
        #define BSP_CFG_SELECTABLE_IRQ_A_CONFIGURATION_ENTRY_NUM  (0U)
        #define BSP_CFG_SELECTABLE_IRQ_SLIXR_CONFIGURATION_ENTRY_START    (0U)
        #define BSP_CFG_SELECTABLE_IRQ_SLIXR_CONFIGURATION_ENTRY_NUM      (16U)
        #define BSP_CFG_SELECTABLE_IRQ_SLIR_CONFIGURATION_ENTRY_START     (0U)
        #define BSP_CFG_SELECTABLE_IRQ_SLIR_CONFIGURATION_ENTRY_NUM       (0U)

		#ifdef __cplusplus
        }
        #endif
        #endif /* VECTOR_DATA_H */
