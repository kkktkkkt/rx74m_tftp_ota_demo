/* generated vector source file - do not edit */
        #include "bsp_api.h"
        /* Do not build these data structures if no interrupts are currently allocated because IAR will have build errors. */
        /* ISR veneer prototypes */
                void isr28_veneer(void) BSP_ATTRIBUTE_ISR;
        void isr105_veneer(void) BSP_ATTRIBUTE_ISR;
        void isr108_veneer(void) BSP_ATTRIBUTE_ISR;
        void isr128_veneer(void) BSP_ATTRIBUTE_ISR;
        void isr129_veneer(void) BSP_ATTRIBUTE_ISR;


        BSP_DONT_REMOVE const fsp_vector_t g_vector_table[BSP_ICU_VECTOR_MAX_ENTRIES] BSP_PLACE_IN_SECTION(BSP_SECTION_APPLICATION_VECTORS) =
        {
            Reserved_Isr, /* ID:0 (Reserved_Isr) */
            Reserved_Isr, /* ID:1 (Reserved_Isr) */
            Reserved_Isr, /* ID:2 (Reserved_Isr) */
            Reserved_Isr, /* ID:3 (Reserved_Isr) */
            Reserved_Isr, /* ID:4 (Reserved_Isr) */
            Reserved_Isr, /* ID:5 (Reserved_Isr) */
            Reserved_Isr, /* ID:6 (Reserved_Isr) */
            Reserved_Isr, /* ID:7 (Reserved_Isr) */
            Reserved_Isr, /* ID:8 (Reserved_Isr) */
            Reserved_Isr, /* ID:9 (Reserved_Isr) */
            Reserved_Isr, /* ID:10 (Reserved_Isr) */
            Reserved_Isr, /* ID:11 (Reserved_Isr) */
            Reserved_Isr, /* ID:12 (Reserved_Isr) */
            Reserved_Isr, /* ID:13 (Reserved_Isr) */
            Reserved_Isr, /* ID:14 (Reserved_Isr) */
            Reserved_Isr, /* ID:15 (Reserved_Isr) */
            Reserved_Isr, /* ID:16 (Reserved_Isr) */
            Reserved_Isr, /* ID:17 (Reserved_Isr) */
            Reserved_Isr, /* ID:18 (Reserved_Isr) */
            Reserved_Isr, /* ID:19 (Reserved_Isr) */
            Reserved_Isr, /* ID:20 (Reserved_Isr) */
            Reserved_Isr, /* ID:21 (Reserved_Isr) */
            Reserved_Isr, /* ID:22 (Reserved_Isr) */
            Reserved_Isr, /* ID:23 (Reserved_Isr) */
            Reserved_Isr, /* ID:24 (Reserved_Isr) */
            Reserved_Isr, /* ID:25 (Reserved_Isr) */
            Reserved_Isr, /* ID:26 (Reserved_Isr) */
            Reserved_Isr, /* ID:27 (Reserved_Isr) */
            isr28_veneer, /* ID:28 CMT0 CMI (Compare match) (cmt_cm_int_isr) */
            Reserved_Isr, /* ID:29 (Reserved_Isr) */
            Reserved_Isr, /* ID:30 (Reserved_Isr) */
            Reserved_Isr, /* ID:31 (Reserved_Isr) */
            Reserved_Isr, /* ID:32 (Reserved_Isr) */
            Reserved_Isr, /* ID:33 (Reserved_Isr) */
            Reserved_Isr, /* ID:34 (Reserved_Isr) */
            Reserved_Isr, /* ID:35 (Reserved_Isr) */
            Reserved_Isr, /* ID:36 (Reserved_Isr) */
            Reserved_Isr, /* ID:37 (Reserved_Isr) */
            Reserved_Isr, /* ID:38 (Reserved_Isr) */
            Reserved_Isr, /* ID:39 (Reserved_Isr) */
            Reserved_Isr, /* ID:40 (Reserved_Isr) */
            Reserved_Isr, /* ID:41 (Reserved_Isr) */
            Reserved_Isr, /* ID:42 (Reserved_Isr) */
            Reserved_Isr, /* ID:43 (Reserved_Isr) */
            Reserved_Isr, /* ID:44 (Reserved_Isr) */
            Reserved_Isr, /* ID:45 (Reserved_Isr) */
            Reserved_Isr, /* ID:46 (Reserved_Isr) */
            Reserved_Isr, /* ID:47 (Reserved_Isr) */
            Reserved_Isr, /* ID:48 (Reserved_Isr) */
            Reserved_Isr, /* ID:49 (Reserved_Isr) */
            Reserved_Isr, /* ID:50 (Reserved_Isr) */
            Reserved_Isr, /* ID:51 (Reserved_Isr) */
            Reserved_Isr, /* ID:52 (Reserved_Isr) */
            Reserved_Isr, /* ID:53 (Reserved_Isr) */
            Reserved_Isr, /* ID:54 (Reserved_Isr) */
            Reserved_Isr, /* ID:55 (Reserved_Isr) */
            Reserved_Isr, /* ID:56 (Reserved_Isr) */
            Reserved_Isr, /* ID:57 (Reserved_Isr) */
            Reserved_Isr, /* ID:58 (Reserved_Isr) */
            Reserved_Isr, /* ID:59 (Reserved_Isr) */
            Reserved_Isr, /* ID:60 (Reserved_Isr) */
            Reserved_Isr, /* ID:61 (Reserved_Isr) */
            Reserved_Isr, /* ID:62 (Reserved_Isr) */
            Reserved_Isr, /* ID:63 (Reserved_Isr) */
            Reserved_Isr, /* ID:64 (Reserved_Isr) */
            Reserved_Isr, /* ID:65 (Reserved_Isr) */
            Reserved_Isr, /* ID:66 (Reserved_Isr) */
            Reserved_Isr, /* ID:67 (Reserved_Isr) */
            Reserved_Isr, /* ID:68 (Reserved_Isr) */
            Reserved_Isr, /* ID:69 (Reserved_Isr) */
            Reserved_Isr, /* ID:70 (Reserved_Isr) */
            Reserved_Isr, /* ID:71 (Reserved_Isr) */
            Reserved_Isr, /* ID:72 (Reserved_Isr) */
            Reserved_Isr, /* ID:73 (Reserved_Isr) */
            Reserved_Isr, /* ID:74 (Reserved_Isr) */
            Reserved_Isr, /* ID:75 (Reserved_Isr) */
            Reserved_Isr, /* ID:76 (Reserved_Isr) */
            Reserved_Isr, /* ID:77 (Reserved_Isr) */
            Reserved_Isr, /* ID:78 (Reserved_Isr) */
            Reserved_Isr, /* ID:79 (Reserved_Isr) */
            Reserved_Isr, /* ID:80 (Reserved_Isr) */
            Reserved_Isr, /* ID:81 (Reserved_Isr) */
            Reserved_Isr, /* ID:82 (Reserved_Isr) */
            Reserved_Isr, /* ID:83 (Reserved_Isr) */
            Reserved_Isr, /* ID:84 (Reserved_Isr) */
            Reserved_Isr, /* ID:85 (Reserved_Isr) */
            Reserved_Isr, /* ID:86 (Reserved_Isr) */
            Reserved_Isr, /* ID:87 (Reserved_Isr) */
            Reserved_Isr, /* ID:88 (Reserved_Isr) */
            Reserved_Isr, /* ID:89 (Reserved_Isr) */
            Reserved_Isr, /* ID:90 (Reserved_Isr) */
            Reserved_Isr, /* ID:91 (Reserved_Isr) */
            Reserved_Isr, /* ID:92 (Reserved_Isr) */
            Reserved_Isr, /* ID:93 (Reserved_Isr) */
            Reserved_Isr, /* ID:94 (Reserved_Isr) */
            Reserved_Isr, /* ID:95 (Reserved_Isr) */
            Reserved_Isr, /* ID:96 (Reserved_Isr) */
            Reserved_Isr, /* ID:97 (Reserved_Isr) */
            Reserved_Isr, /* ID:98 (Reserved_Isr) */
            Reserved_Isr, /* ID:99 (Reserved_Isr) */
            Reserved_Isr, /* ID:100 (Reserved_Isr) */
            Reserved_Isr, /* ID:101 (Reserved_Isr) */
            Reserved_Isr, /* ID:102 (Reserved_Isr) */
            Reserved_Isr, /* ID:103 (Reserved_Isr) */
            Reserved_Isr, /* ID:104 (Reserved_Isr) */
            isr105_veneer, /* ID:105 (group_irq_isr) */
            Reserved_Isr, /* ID:106 (Reserved_Isr) */
            Reserved_Isr, /* ID:107 (Reserved_Isr) */
            isr108_veneer, /* ID:108 (group_irq_isr) */
            Reserved_Isr, /* ID:109 (Reserved_Isr) */
            Reserved_Isr, /* ID:110 (Reserved_Isr) */
            Reserved_Isr, /* ID:111 (Reserved_Isr) */
            Reserved_Isr, /* ID:112 (Reserved_Isr) */
            Reserved_Isr, /* ID:113 (Reserved_Isr) */
            Reserved_Isr, /* ID:114 (Reserved_Isr) */
            Reserved_Isr, /* ID:115 (Reserved_Isr) */
            Reserved_Isr, /* ID:116 (Reserved_Isr) */
            Reserved_Isr, /* ID:117 (Reserved_Isr) */
            Reserved_Isr, /* ID:118 (Reserved_Isr) */
            Reserved_Isr, /* ID:119 (Reserved_Isr) */
            Reserved_Isr, /* ID:120 (Reserved_Isr) */
            Reserved_Isr, /* ID:121 (Reserved_Isr) */
            Reserved_Isr, /* ID:122 (Reserved_Isr) */
            Reserved_Isr, /* ID:123 (Reserved_Isr) */
            Reserved_Isr, /* ID:124 (Reserved_Isr) */
            Reserved_Isr, /* ID:125 (Reserved_Isr) */
            Reserved_Isr, /* ID:126 (Reserved_Isr) */
            Reserved_Isr, /* ID:127 (Reserved_Isr) */
            isr128_veneer, /* ID:X RSCI12 RXI (Receive data full) (sci_b_uart_rxi_isr) */
            isr129_veneer, /* ID:X RSCI12 TXI (Transmit data empty) (sci_b_uart_txi_isr) */
            Reserved_Isr, /* ID:130 (Reserved_Isr) */
            Reserved_Isr, /* ID:131 (Reserved_Isr) */
            Reserved_Isr, /* ID:132 (Reserved_Isr) */
            Reserved_Isr, /* ID:133 (Reserved_Isr) */
            Reserved_Isr, /* ID:134 (Reserved_Isr) */
            Reserved_Isr, /* ID:135 (Reserved_Isr) */
            Reserved_Isr, /* ID:136 (Reserved_Isr) */
            Reserved_Isr, /* ID:137 (Reserved_Isr) */
            Reserved_Isr, /* ID:138 (Reserved_Isr) */
            Reserved_Isr, /* ID:139 (Reserved_Isr) */
            Reserved_Isr, /* ID:140 (Reserved_Isr) */
            Reserved_Isr, /* ID:141 (Reserved_Isr) */
            Reserved_Isr, /* ID:142 (Reserved_Isr) */
            Reserved_Isr, /* ID:143 (Reserved_Isr) */
            Reserved_Isr, /* ID:144 (Reserved_Isr) */
            Reserved_Isr, /* ID:145 (Reserved_Isr) */
            Reserved_Isr, /* ID:146 (Reserved_Isr) */
            Reserved_Isr, /* ID:147 (Reserved_Isr) */
            Reserved_Isr, /* ID:148 (Reserved_Isr) */
            Reserved_Isr, /* ID:149 (Reserved_Isr) */
            Reserved_Isr, /* ID:150 (Reserved_Isr) */
            Reserved_Isr, /* ID:151 (Reserved_Isr) */
            Reserved_Isr, /* ID:152 (Reserved_Isr) */
            Reserved_Isr, /* ID:153 (Reserved_Isr) */
            Reserved_Isr, /* ID:154 (Reserved_Isr) */
            Reserved_Isr, /* ID:155 (Reserved_Isr) */
            Reserved_Isr, /* ID:156 (Reserved_Isr) */
            Reserved_Isr, /* ID:157 (Reserved_Isr) */
            Reserved_Isr, /* ID:158 (Reserved_Isr) */
            Reserved_Isr, /* ID:159 (Reserved_Isr) */
            Reserved_Isr, /* ID:160 (Reserved_Isr) */
            Reserved_Isr, /* ID:161 (Reserved_Isr) */
            Reserved_Isr, /* ID:162 (Reserved_Isr) */
            Reserved_Isr, /* ID:163 (Reserved_Isr) */
            Reserved_Isr, /* ID:164 (Reserved_Isr) */
            Reserved_Isr, /* ID:165 (Reserved_Isr) */
            Reserved_Isr, /* ID:166 (Reserved_Isr) */
            Reserved_Isr, /* ID:167 (Reserved_Isr) */
            Reserved_Isr, /* ID:168 (Reserved_Isr) */
            Reserved_Isr, /* ID:169 (Reserved_Isr) */
            Reserved_Isr, /* ID:170 (Reserved_Isr) */
            Reserved_Isr, /* ID:171 (Reserved_Isr) */
            Reserved_Isr, /* ID:172 (Reserved_Isr) */
            Reserved_Isr, /* ID:173 (Reserved_Isr) */
            Reserved_Isr, /* ID:174 (Reserved_Isr) */
            Reserved_Isr, /* ID:175 (Reserved_Isr) */
            Reserved_Isr, /* ID:176 (Reserved_Isr) */
            Reserved_Isr, /* ID:177 (Reserved_Isr) */
            Reserved_Isr, /* ID:178 (Reserved_Isr) */
            Reserved_Isr, /* ID:179 (Reserved_Isr) */
            Reserved_Isr, /* ID:180 (Reserved_Isr) */
            Reserved_Isr, /* ID:181 (Reserved_Isr) */
            Reserved_Isr, /* ID:182 (Reserved_Isr) */
            Reserved_Isr, /* ID:183 (Reserved_Isr) */
            Reserved_Isr, /* ID:184 (Reserved_Isr) */
            Reserved_Isr, /* ID:185 (Reserved_Isr) */
            Reserved_Isr, /* ID:186 (Reserved_Isr) */
            Reserved_Isr, /* ID:187 (Reserved_Isr) */
            Reserved_Isr, /* ID:188 (Reserved_Isr) */
            Reserved_Isr, /* ID:189 (Reserved_Isr) */
            Reserved_Isr, /* ID:190 (Reserved_Isr) */
            Reserved_Isr, /* ID:191 (Reserved_Isr) */
            Reserved_Isr, /* ID:192 (Reserved_Isr) */
            Reserved_Isr, /* ID:193 (Reserved_Isr) */
            Reserved_Isr, /* ID:194 (Reserved_Isr) */
            Reserved_Isr, /* ID:195 (Reserved_Isr) */
            Reserved_Isr, /* ID:196 (Reserved_Isr) */
            Reserved_Isr, /* ID:197 (Reserved_Isr) */
            Reserved_Isr, /* ID:198 (Reserved_Isr) */
            Reserved_Isr, /* ID:199 (Reserved_Isr) */
            Reserved_Isr, /* ID:200 (Reserved_Isr) */
            Reserved_Isr, /* ID:201 (Reserved_Isr) */
            Reserved_Isr, /* ID:202 (Reserved_Isr) */
            Reserved_Isr, /* ID:203 (Reserved_Isr) */
            Reserved_Isr, /* ID:204 (Reserved_Isr) */
            Reserved_Isr, /* ID:205 (Reserved_Isr) */
            Reserved_Isr, /* ID:206 (Reserved_Isr) */
            Reserved_Isr, /* ID:207 (Reserved_Isr) */
            Reserved_Isr, /* ID:208 (Reserved_Isr) */
            Reserved_Isr, /* ID:209 (Reserved_Isr) */
            Reserved_Isr, /* ID:210 (Reserved_Isr) */
            Reserved_Isr, /* ID:211 (Reserved_Isr) */
            Reserved_Isr, /* ID:212 (Reserved_Isr) */
            Reserved_Isr, /* ID:213 (Reserved_Isr) */
            Reserved_Isr, /* ID:214 (Reserved_Isr) */
            Reserved_Isr, /* ID:215 (Reserved_Isr) */
            Reserved_Isr, /* ID:216 (Reserved_Isr) */
            Reserved_Isr, /* ID:217 (Reserved_Isr) */
            Reserved_Isr, /* ID:218 (Reserved_Isr) */
            Reserved_Isr, /* ID:219 (Reserved_Isr) */
            Reserved_Isr, /* ID:220 (Reserved_Isr) */
            Reserved_Isr, /* ID:221 (Reserved_Isr) */
            Reserved_Isr, /* ID:222 (Reserved_Isr) */
            Reserved_Isr, /* ID:223 (Reserved_Isr) */
            Reserved_Isr, /* ID:224 (Reserved_Isr) */
            Reserved_Isr, /* ID:225 (Reserved_Isr) */
            Reserved_Isr, /* ID:226 (Reserved_Isr) */
            Reserved_Isr, /* ID:227 (Reserved_Isr) */
            Reserved_Isr, /* ID:228 (Reserved_Isr) */
            Reserved_Isr, /* ID:229 (Reserved_Isr) */
            Reserved_Isr, /* ID:230 (Reserved_Isr) */
            Reserved_Isr, /* ID:231 (Reserved_Isr) */
            Reserved_Isr, /* ID:232 (Reserved_Isr) */
            Reserved_Isr, /* ID:233 (Reserved_Isr) */
            Reserved_Isr, /* ID:234 (Reserved_Isr) */
            Reserved_Isr, /* ID:235 (Reserved_Isr) */
            Reserved_Isr, /* ID:236 (Reserved_Isr) */
            Reserved_Isr, /* ID:237 (Reserved_Isr) */
            Reserved_Isr, /* ID:238 (Reserved_Isr) */
            Reserved_Isr, /* ID:239 (Reserved_Isr) */
            Reserved_Isr, /* ID:240 (Reserved_Isr) */
            Reserved_Isr, /* ID:241 (Reserved_Isr) */
            Reserved_Isr, /* ID:242 (Reserved_Isr) */
            Reserved_Isr, /* ID:243 (Reserved_Isr) */
            Reserved_Isr, /* ID:244 (Reserved_Isr) */
            Reserved_Isr, /* ID:245 (Reserved_Isr) */
            Reserved_Isr, /* ID:246 (Reserved_Isr) */
            Reserved_Isr, /* ID:247 (Reserved_Isr) */
            Reserved_Isr, /* ID:248 (Reserved_Isr) */
            Reserved_Isr, /* ID:249 (Reserved_Isr) */
            Reserved_Isr, /* ID:250 (Reserved_Isr) */
            Reserved_Isr, /* ID:251 (Reserved_Isr) */
            Reserved_Isr, /* ID:252 (Reserved_Isr) */
            Reserved_Isr, /* ID:253 (Reserved_Isr) */
            Reserved_Isr, /* ID:254 (Reserved_Isr) */
            Reserved_Isr, /* ID:255 (Reserved_Isr) */
        };
        const bsp_interrupt_event_t g_interrupt_event_link_select[] =
        {
              BSP_PRV_IELS_ENUM(EVENT_RSCI12_RXI), /* ID:128 (ID:X RSCI12 RXI (Receive data full)) */
              BSP_PRV_IELS_ENUM(EVENT_RSCI12_TXI), /* ID:129 (ID:X RSCI12 TXI (Transmit data empty)) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:130 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:131 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:132 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:133 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:134 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:135 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:136 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:137 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:138 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:139 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:140 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:141 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:142 (No interrupt source selected) */
              BSP_PRV_IELS_ENUM(EVENT_NONE), /* ID:143 (No interrupt source selected) */
        };
        bsp_grp_irq_cb_t g_bsp_group_irq_callback_list[BSP_FEATURE_GROUP_IRQ_NUM_INTERRUPTS][BSP_FEATURE_GROUP_IRQ_NUM_FACTORS] =
        {
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPIE0
        {
            NULL, /* ID:GROUPIE0-0 */
            NULL, /* ID:GROUPIE0-1 */
            NULL, /* ID:GROUPIE0-2 */
            NULL, /* ID:GROUPIE0-3 */
            NULL, /* ID:GROUPIE0-4 */
            NULL, /* ID:GROUPIE0-5 */
            NULL, /* ID:GROUPIE0-6 */
            NULL, /* ID:GROUPIE0-7 */
            NULL, /* ID:GROUPIE0-8 */
            NULL, /* ID:GROUPIE0-9 */
            NULL, /* ID:GROUPIE0-10 */
            NULL, /* ID:GROUPIE0-11 */
            NULL, /* ID:GROUPIE0-12 */
            NULL, /* ID:GROUPIE0-13 */
            NULL, /* ID:GROUPIE0-14 */
            NULL, /* ID:GROUPIE0-15 */
            NULL, /* ID:GROUPIE0-16 */
            NULL, /* ID:GROUPIE0-17 */
            NULL, /* ID:GROUPIE0-18 */
            NULL, /* ID:GROUPIE0-19 */
            NULL, /* ID:GROUPIE0-20 */
            NULL, /* ID:GROUPIE0-21 */
            NULL, /* ID:GROUPIE0-22 */
            NULL, /* ID:GROUPIE0-23 */
            NULL, /* ID:GROUPIE0-24 */
            NULL, /* ID:GROUPIE0-25 */
            NULL, /* ID:GROUPIE0-26 */
            NULL, /* ID:GROUPIE0-27 */
            NULL, /* ID:GROUPIE0-28 */
            NULL, /* ID:GROUPIE0-29 */
            NULL, /* ID:GROUPIE0-30 */
            NULL, /* ID:GROUPIE0-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPBE0
        {
            NULL, /* ID:GROUPBE0-0 */
            NULL, /* ID:GROUPBE0-1 */
            NULL, /* ID:GROUPBE0-2 */
            NULL, /* ID:GROUPBE0-3 */
            NULL, /* ID:GROUPBE0-4 */
            NULL, /* ID:GROUPBE0-5 */
            NULL, /* ID:GROUPBE0-6 */
            NULL, /* ID:GROUPBE0-7 */
            NULL, /* ID:GROUPBE0-8 */
            NULL, /* ID:GROUPBE0-9 */
            NULL, /* ID:GROUPBE0-10 */
            NULL, /* ID:GROUPBE0-11 */
            NULL, /* ID:GROUPBE0-12 */
            NULL, /* ID:GROUPBE0-13 */
            NULL, /* ID:GROUPBE0-14 */
            NULL, /* ID:GROUPBE0-15 */
            NULL, /* ID:GROUPBE0-16 */
            NULL, /* ID:GROUPBE0-17 */
            NULL, /* ID:GROUPBE0-18 */
            NULL, /* ID:GROUPBE0-19 */
            NULL, /* ID:GROUPBE0-20 */
            NULL, /* ID:GROUPBE0-21 */
            NULL, /* ID:GROUPBE0-22 */
            NULL, /* ID:GROUPBE0-23 */
            NULL, /* ID:GROUPBE0-24 */
            NULL, /* ID:GROUPBE0-25 */
            NULL, /* ID:GROUPBE0-26 */
            NULL, /* ID:GROUPBE0-27 */
            NULL, /* ID:GROUPBE0-28 */
            NULL, /* ID:GROUPBE0-29 */
            NULL, /* ID:GROUPBE0-30 */
            NULL, /* ID:GROUPBE0-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPIL0
        {
            NULL, /* ID:GROUPIL0-0 */
            NULL, /* ID:GROUPIL0-1 */
            NULL, /* ID:GROUPIL0-2 */
            NULL, /* ID:GROUPIL0-3 */
            NULL, /* ID:GROUPIL0-4 */
            NULL, /* ID:GROUPIL0-5 */
            NULL, /* ID:GROUPIL0-6 */
            NULL, /* ID:GROUPIL0-7 */
            NULL, /* ID:GROUPIL0-8 */
            NULL, /* ID:GROUPIL0-9 */
            NULL, /* ID:GROUPIL0-10 */
            NULL, /* ID:GROUPIL0-11 */
            NULL, /* ID:GROUPIL0-12 */
            NULL, /* ID:GROUPIL0-13 */
            NULL, /* ID:GROUPIL0-14 */
            NULL, /* ID:GROUPIL0-15 */
            NULL, /* ID:GROUPIL0-16 */
            NULL, /* ID:GROUPIL0-17 */
            NULL, /* ID:GROUPIL0-18 */
            NULL, /* ID:GROUPIL0-19 */
            NULL, /* ID:GROUPIL0-20 */
            NULL, /* ID:GROUPIL0-21 */
            NULL, /* ID:GROUPIL0-22 */
            NULL, /* ID:GROUPIL0-23 */
            NULL, /* ID:GROUPIL0-24 */
            NULL, /* ID:GROUPIL0-25 */
            NULL, /* ID:GROUPIL0-26 */
            NULL, /* ID:GROUPIL0-27 */
            NULL, /* ID:GROUPIL0-28 */
            NULL, /* ID:GROUPIL0-29 */
            NULL, /* ID:GROUPIL0-30 */
            NULL, /* ID:GROUPIL0-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPIL1
        {
            NULL, /* ID:GROUPIL1-0 */
            NULL, /* ID:GROUPIL1-1 */
            NULL, /* ID:GROUPIL1-2 */
            NULL, /* ID:GROUPIL1-3 */
            NULL, /* ID:GROUPIL1-4 */
            NULL, /* ID:GROUPIL1-5 */
            NULL, /* ID:GROUPIL1-6 */
            NULL, /* ID:GROUPIL1-7 */
            NULL, /* ID:GROUPIL1-8 */
            NULL, /* ID:GROUPIL1-9 */
            NULL, /* ID:GROUPIL1-10 */
            NULL, /* ID:GROUPIL1-11 */
            NULL, /* ID:GROUPIL1-12 */
            NULL, /* ID:GROUPIL1-13 */
            NULL, /* ID:GROUPIL1-14 */
            NULL, /* ID:GROUPIL1-15 */
            NULL, /* ID:GROUPIL1-16 */
            NULL, /* ID:GROUPIL1-17 */
            NULL, /* ID:GROUPIL1-18 */
            NULL, /* ID:GROUPIL1-19 */
            NULL, /* ID:GROUPIL1-20 */
            NULL, /* ID:GROUPIL1-21 */
            NULL, /* ID:GROUPIL1-22 */
            NULL, /* ID:GROUPIL1-23 */
            NULL, /* ID:GROUPIL1-24 */
            NULL, /* ID:GROUPIL1-25 */
            NULL, /* ID:GROUPIL1-26 */
            NULL, /* ID:GROUPIL1-27 */
            NULL, /* ID:GROUPIL1-28 */
            NULL, /* ID:GROUPIL1-29 */
            NULL, /* ID:GROUPIL1-30 */
            NULL, /* ID:GROUPIL1-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPBL0
        {
            NULL, /* ID:GROUPBL0-0 */
            NULL, /* ID:GROUPBL0-1 */
            NULL, /* ID:GROUPBL0-2 */
            NULL, /* ID:GROUPBL0-3 */
            NULL, /* ID:GROUPBL0-4 */
            NULL, /* ID:GROUPBL0-5 */
            NULL, /* ID:GROUPBL0-6 */
            NULL, /* ID:GROUPBL0-7 */
            NULL, /* ID:GROUPBL0-8 */
            NULL, /* ID:GROUPBL0-9 */
            NULL, /* ID:GROUPBL0-10 */
            NULL, /* ID:GROUPBL0-11 */
            NULL, /* ID:GROUPBL0-12 */
            NULL, /* ID:GROUPBL0-13 */
            NULL, /* ID:GROUPBL0-14 */
            NULL, /* ID:GROUPBL0-15 */
            NULL, /* ID:GROUPBL0-16 */
            NULL, /* ID:GROUPBL0-17 */
            NULL, /* ID:GROUPBL0-18 */
            NULL, /* ID:GROUPBL0-19 */
            NULL, /* ID:GROUPBL0-20 */
            NULL, /* ID:GROUPBL0-21 */
            NULL, /* ID:GROUPBL0-22 */
            NULL, /* ID:GROUPBL0-23 */
            NULL, /* ID:GROUPBL0-24 */
            NULL, /* ID:GROUPBL0-25 */
            NULL, /* ID:GROUPBL0-26 */
            NULL, /* ID:GROUPBL0-27 */
            NULL, /* ID:GROUPBL0-28 */
            NULL, /* ID:GROUPBL0-29 */
            NULL, /* ID:GROUPBL0-30 */
            NULL, /* ID:GROUPBL0-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPBL1
        {
            NULL, /* ID:GROUPBL1-0 */
            NULL, /* ID:GROUPBL1-1 */
            NULL, /* ID:GROUPBL1-2 */
            NULL, /* ID:GROUPBL1-3 */
            NULL, /* ID:GROUPBL1-4 */
            NULL, /* ID:GROUPBL1-5 */
            NULL, /* ID:GROUPBL1-6 */
            NULL, /* ID:GROUPBL1-7 */
            NULL, /* ID:GROUPBL1-8 */
            NULL, /* ID:GROUPBL1-9 */
            NULL, /* ID:GROUPBL1-10 */
            NULL, /* ID:GROUPBL1-11 */
            NULL, /* ID:GROUPBL1-12 */
            NULL, /* ID:GROUPBL1-13 */
            NULL, /* ID:GROUPBL1-14 */
            NULL, /* ID:GROUPBL1-15 */
            NULL, /* ID:GROUPBL1-16 */
            NULL, /* ID:GROUPBL1-17 */
            NULL, /* ID:GROUPBL1-18 */
            NULL, /* ID:GROUPBL1-19 */
            NULL, /* ID:GROUPBL1-20 */
            NULL, /* ID:GROUPBL1-21 */
            NULL, /* ID:GROUPBL1-22 */
            NULL, /* ID:GROUPBL1-23 */
            NULL, /* ID:GROUPBL1-24 */
            NULL, /* ID:GROUPBL1-25 */
            NULL, /* ID:GROUPBL1-26 */
            NULL, /* ID:GROUPBL1-27 */
            NULL, /* ID:GROUPBL1-28 */
            NULL, /* ID:GROUPBL1-29 */
            NULL, /* ID:GROUPBL1-30 */
            NULL, /* ID:GROUPBL1-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPBL2
        {
            NULL, /* ID:GROUPBL2-0 */
            NULL, /* ID:GROUPBL2-1 */
            NULL, /* ID:GROUPBL2-2 */
            NULL, /* ID:GROUPBL2-3 */
            NULL, /* ID:GROUPBL2-4 */
            NULL, /* ID:GROUPBL2-5 */
            NULL, /* ID:GROUPBL2-6 */
            NULL, /* ID:GROUPBL2-7 */
            NULL, /* ID:GROUPBL2-8 */
            NULL, /* ID:GROUPBL2-9 */
            NULL, /* ID:GROUPBL2-10 */
            NULL, /* ID:GROUPBL2-11 */
            NULL, /* ID:GROUPBL2-12 */
            NULL, /* ID:GROUPBL2-13 */
            NULL, /* ID:GROUPBL2-14 */
            NULL, /* ID:GROUPBL2-15 */
            NULL, /* ID:GROUPBL2-16 */
            NULL, /* ID:GROUPBL2-17 */
            NULL, /* ID:GROUPBL2-18 */
            NULL, /* ID:GROUPBL2-19 */
            NULL, /* ID:GROUPBL2-20 */
            NULL, /* ID:GROUPBL2-21 */
            NULL, /* ID:GROUPBL2-22 */
            NULL, /* ID:GROUPBL2-23 */
            NULL, /* ID:GROUPBL2-24 */
            NULL, /* ID:GROUPBL2-25 */
            NULL, /* ID:GROUPBL2-26 */
            NULL, /* ID:GROUPBL2-27 */
            NULL, /* ID:GROUPBL2-28 */
            NULL, /* ID:GROUPBL2-29 */
            NULL, /* ID:GROUPBL2-30 */
            NULL, /* ID:GROUPBL2-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPAL0
        {
            NULL, /* ID:GROUPAL0-0 */
            NULL, /* ID:GROUPAL0-1 */
            NULL, /* ID:GROUPAL0-2 */
            NULL, /* ID:GROUPAL0-3 */
            NULL, /* ID:GROUPAL0-4 */
            NULL, /* ID:GROUPAL0-5 */
            NULL, /* ID:GROUPAL0-6 */
            NULL, /* ID:GROUPAL0-7 */
            NULL, /* ID:GROUPAL0-8 */
            NULL, /* ID:GROUPAL0-9 */
            NULL, /* ID:GROUPAL0-10 */
            NULL, /* ID:GROUPAL0-11 */
            NULL, /* ID:GROUPAL0-12 */
            NULL, /* ID:GROUPAL0-13 */
            NULL, /* ID:GROUPAL0-14 */
            NULL, /* ID:GROUPAL0-15 */
            NULL, /* ID:GROUPAL0-16 */
            NULL, /* ID:GROUPAL0-17 */
            NULL, /* ID:GROUPAL0-18 */
            NULL, /* ID:GROUPAL0-19 */
            NULL, /* ID:GROUPAL0-20 */
            NULL, /* ID:GROUPAL0-21 */
            NULL, /* ID:GROUPAL0-22 */
            NULL, /* ID:GROUPAL0-23 */
            NULL, /* ID:GROUPAL0-24 */
            NULL, /* ID:GROUPAL0-25 */
            NULL, /* ID:GROUPAL0-26 */
            NULL, /* ID:GROUPAL0-27 */
            NULL, /* ID:GROUPAL0-28 */
            NULL, /* ID:GROUPAL0-29 */
            NULL, /* ID:GROUPAL0-30 */
            NULL, /* ID:GROUPAL0-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPAL1
        {
            NULL, /* ID:GROUPAL1-0 */
            NULL, /* ID:GROUPAL1-1 */
            NULL, /* ID:GROUPAL1-2 */
            NULL, /* ID:GROUPAL1-3 */
            NULL, /* ID:GROUPAL1-4 */
            NULL, /* ID:GROUPAL1-5 */
            sci_b_uart_tei_isr, /* ID:105-6 GROUPAL1 RSCI12 TEI (Transmit end) */
            sci_b_uart_eri_isr, /* ID:105-7 GROUPAL1 RSCI12 ERI (Receive error) */
            NULL, /* ID:GROUPAL1-8 */
            NULL, /* ID:GROUPAL1-9 */
            NULL, /* ID:GROUPAL1-10 */
            NULL, /* ID:GROUPAL1-11 */
            NULL, /* ID:GROUPAL1-12 */
            NULL, /* ID:GROUPAL1-13 */
            NULL, /* ID:GROUPAL1-14 */
            NULL, /* ID:GROUPAL1-15 */
            NULL, /* ID:GROUPAL1-16 */
            NULL, /* ID:GROUPAL1-17 */
            NULL, /* ID:GROUPAL1-18 */
            NULL, /* ID:GROUPAL1-19 */
            NULL, /* ID:GROUPAL1-20 */
            NULL, /* ID:GROUPAL1-21 */
            NULL, /* ID:GROUPAL1-22 */
            NULL, /* ID:GROUPAL1-23 */
            NULL, /* ID:GROUPAL1-24 */
            NULL, /* ID:GROUPAL1-25 */
            NULL, /* ID:GROUPAL1-26 */
            NULL, /* ID:GROUPAL1-27 */
            NULL, /* ID:GROUPAL1-28 */
            NULL, /* ID:GROUPAL1-29 */
            NULL, /* ID:GROUPAL1-30 */
            NULL, /* ID:GROUPAL1-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPAL2
        {
            NULL, /* ID:GROUPAL2-0 */
            NULL, /* ID:GROUPAL2-1 */
            NULL, /* ID:GROUPAL2-2 */
            NULL, /* ID:GROUPAL2-3 */
            NULL, /* ID:GROUPAL2-4 */
            NULL, /* ID:GROUPAL2-5 */
            NULL, /* ID:GROUPAL2-6 */
            NULL, /* ID:GROUPAL2-7 */
            NULL, /* ID:GROUPAL2-8 */
            NULL, /* ID:GROUPAL2-9 */
            NULL, /* ID:GROUPAL2-10 */
            NULL, /* ID:GROUPAL2-11 */
            NULL, /* ID:GROUPAL2-12 */
            NULL, /* ID:GROUPAL2-13 */
            NULL, /* ID:GROUPAL2-14 */
            NULL, /* ID:GROUPAL2-15 */
            NULL, /* ID:GROUPAL2-16 */
            NULL, /* ID:GROUPAL2-17 */
            NULL, /* ID:GROUPAL2-18 */
            NULL, /* ID:GROUPAL2-19 */
            NULL, /* ID:GROUPAL2-20 */
            NULL, /* ID:GROUPAL2-21 */
            NULL, /* ID:GROUPAL2-22 */
            NULL, /* ID:GROUPAL2-23 */
            NULL, /* ID:GROUPAL2-24 */
            NULL, /* ID:GROUPAL2-25 */
            NULL, /* ID:GROUPAL2-26 */
            NULL, /* ID:GROUPAL2-27 */
            NULL, /* ID:GROUPAL2-28 */
            NULL, /* ID:GROUPAL2-29 */
            NULL, /* ID:GROUPAL2-30 */
            NULL, /* ID:GROUPAL2-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPAL3
        {
            NULL, /* ID:GROUPAL3-0 */
            NULL, /* ID:GROUPAL3-1 */
            NULL, /* ID:GROUPAL3-2 */
            NULL, /* ID:GROUPAL3-3 */
            NULL, /* ID:GROUPAL3-4 */
            NULL, /* ID:GROUPAL3-5 */
            NULL, /* ID:GROUPAL3-6 */
            NULL, /* ID:GROUPAL3-7 */
            NULL, /* ID:GROUPAL3-8 */
            NULL, /* ID:GROUPAL3-9 */
            NULL, /* ID:GROUPAL3-10 */
            NULL, /* ID:GROUPAL3-11 */
            NULL, /* ID:GROUPAL3-12 */
            NULL, /* ID:GROUPAL3-13 */
            NULL, /* ID:GROUPAL3-14 */
            NULL, /* ID:GROUPAL3-15 */
            NULL, /* ID:GROUPAL3-16 */
            NULL, /* ID:GROUPAL3-17 */
            NULL, /* ID:GROUPAL3-18 */
            NULL, /* ID:GROUPAL3-19 */
            NULL, /* ID:GROUPAL3-20 */
            NULL, /* ID:GROUPAL3-21 */
            NULL, /* ID:GROUPAL3-22 */
            NULL, /* ID:GROUPAL3-23 */
            NULL, /* ID:GROUPAL3-24 */
            NULL, /* ID:GROUPAL3-25 */
            NULL, /* ID:GROUPAL3-26 */
            NULL, /* ID:GROUPAL3-27 */
            NULL, /* ID:GROUPAL3-28 */
            NULL, /* ID:GROUPAL3-29 */
            NULL, /* ID:GROUPAL3-30 */
            NULL, /* ID:GROUPAL3-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPAL4
        {
            NULL, /* ID:GROUPAL4-0 */
            NULL, /* ID:GROUPAL4-1 */
            NULL, /* ID:GROUPAL4-2 */
            layer3_switch_eaei_isr, /* ID:108-3 GROUPAL4 ETHER EAEI0 (ETHA0 error interrupt) */
            layer3_switch_eaei_isr, /* ID:108-4 GROUPAL4 ETHER EAEI1 (ETHA1 error interrupt) */
            NULL, /* ID:GROUPAL4-5 */
            NULL, /* ID:GROUPAL4-6 */
            NULL, /* ID:GROUPAL4-7 */
            NULL, /* ID:GROUPAL4-8 */
            NULL, /* ID:GROUPAL4-9 */
            NULL, /* ID:GROUPAL4-10 */
            NULL, /* ID:GROUPAL4-11 */
            layer3_switch_gwdi_isr, /* ID:108-12 GROUPAL4 ETHER GWDI0 (GWCA0 data interrupt 0) */
            NULL, /* ID:GROUPAL4-13 */
            NULL, /* ID:GROUPAL4-14 */
            NULL, /* ID:GROUPAL4-15 */
            NULL, /* ID:GROUPAL4-16 */
            NULL, /* ID:GROUPAL4-17 */
            NULL, /* ID:GROUPAL4-18 */
            NULL, /* ID:GROUPAL4-19 */
            NULL, /* ID:GROUPAL4-20 */
            NULL, /* ID:GROUPAL4-21 */
            NULL, /* ID:GROUPAL4-22 */
            NULL, /* ID:GROUPAL4-23 */
            NULL, /* ID:GROUPAL4-24 */
            NULL, /* ID:GROUPAL4-25 */
            NULL, /* ID:GROUPAL4-26 */
            NULL, /* ID:GROUPAL4-27 */
            NULL, /* ID:GROUPAL4-28 */
            NULL, /* ID:GROUPAL4-29 */
            NULL, /* ID:GROUPAL4-30 */
            NULL, /* ID:GROUPAL4-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPAL5
        {
            NULL, /* ID:GROUPAL5-0 */
            NULL, /* ID:GROUPAL5-1 */
            NULL, /* ID:GROUPAL5-2 */
            NULL, /* ID:GROUPAL5-3 */
            NULL, /* ID:GROUPAL5-4 */
            NULL, /* ID:GROUPAL5-5 */
            NULL, /* ID:GROUPAL5-6 */
            NULL, /* ID:GROUPAL5-7 */
            NULL, /* ID:GROUPAL5-8 */
            NULL, /* ID:GROUPAL5-9 */
            NULL, /* ID:GROUPAL5-10 */
            NULL, /* ID:GROUPAL5-11 */
            NULL, /* ID:GROUPAL5-12 */
            NULL, /* ID:GROUPAL5-13 */
            NULL, /* ID:GROUPAL5-14 */
            NULL, /* ID:GROUPAL5-15 */
            NULL, /* ID:GROUPAL5-16 */
            NULL, /* ID:GROUPAL5-17 */
            NULL, /* ID:GROUPAL5-18 */
            NULL, /* ID:GROUPAL5-19 */
            NULL, /* ID:GROUPAL5-20 */
            NULL, /* ID:GROUPAL5-21 */
            NULL, /* ID:GROUPAL5-22 */
            NULL, /* ID:GROUPAL5-23 */
            NULL, /* ID:GROUPAL5-24 */
            NULL, /* ID:GROUPAL5-25 */
            NULL, /* ID:GROUPAL5-26 */
            NULL, /* ID:GROUPAL5-27 */
            NULL, /* ID:GROUPAL5-28 */
            NULL, /* ID:GROUPAL5-29 */
            NULL, /* ID:GROUPAL5-30 */
            NULL, /* ID:GROUPAL5-31 */
        },
    #endif
    #if BSP_FEATURE_ICU_HAS_GRP_IRQ_GROUPAL6
        {
            NULL, /* ID:GROUPAL6-0 */
            NULL, /* ID:GROUPAL6-1 */
            NULL, /* ID:GROUPAL6-2 */
            NULL, /* ID:GROUPAL6-3 */
            NULL, /* ID:GROUPAL6-4 */
            NULL, /* ID:GROUPAL6-5 */
            NULL, /* ID:GROUPAL6-6 */
            NULL, /* ID:GROUPAL6-7 */
            NULL, /* ID:GROUPAL6-8 */
            NULL, /* ID:GROUPAL6-9 */
            NULL, /* ID:GROUPAL6-10 */
            NULL, /* ID:GROUPAL6-11 */
            NULL, /* ID:GROUPAL6-12 */
            NULL, /* ID:GROUPAL6-13 */
            NULL, /* ID:GROUPAL6-14 */
            NULL, /* ID:GROUPAL6-15 */
            NULL, /* ID:GROUPAL6-16 */
            NULL, /* ID:GROUPAL6-17 */
            NULL, /* ID:GROUPAL6-18 */
            NULL, /* ID:GROUPAL6-19 */
            NULL, /* ID:GROUPAL6-20 */
            NULL, /* ID:GROUPAL6-21 */
            NULL, /* ID:GROUPAL6-22 */
            NULL, /* ID:GROUPAL6-23 */
            NULL, /* ID:GROUPAL6-24 */
            NULL, /* ID:GROUPAL6-25 */
            NULL, /* ID:GROUPAL6-26 */
            NULL, /* ID:GROUPAL6-27 */
            NULL, /* ID:GROUPAL6-28 */
            NULL, /* ID:GROUPAL6-29 */
            NULL, /* ID:GROUPAL6-30 */
            NULL, /* ID:GROUPAL6-31 */
        },
    #endif
    };

    #if BSP_FEATURE_ICU_HAS_DMAC_GRP_IRQ
        bsp_grp_irq_cb_t g_bsp_dmac_group_irq_callback_list[BSP_FEATURE_DMAC_MAX_CHANNEL] =
        {
            NULL, /* ID:124-0 */
            NULL, /* ID:124-1 */
            NULL, /* ID:124-2 */
            NULL, /* ID:124-3 */
            NULL, /* ID:124-4 */
            NULL, /* ID:124-5 */
            NULL, /* ID:124-6 */
            NULL, /* ID:124-7 */
    };
    #endif

    #if defined(__GNUC__) || defined(__ICCRX__)
        /* Note: This ISR veneer function is generated by FSP Configurator. */
        void isr28_veneer(void) {
            BSP_ICU_IRQ_HANDLER(28, cmt_cm_int_isr);
        }
        void isr105_veneer(void) {
            BSP_ICU_IRQ_HANDLER(105, group_irq_isr);
        }
        void isr108_veneer(void) {
            BSP_ICU_IRQ_HANDLER(108, group_irq_isr);
        }
        void isr128_veneer(void) {
            BSP_ICU_IRQ_HANDLER(128, sci_b_uart_rxi_isr);
        }
        void isr129_veneer(void) {
            BSP_ICU_IRQ_HANDLER(129, sci_b_uart_txi_isr);
        }
    #endif
