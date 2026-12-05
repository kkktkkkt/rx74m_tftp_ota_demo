/* generated common source file - do not edit */
#include "common_data.h"


mram_instance_ctrl_t g_mram0_ctrl;
const flash_cfg_t g_mram0_cfg =
{
    .data_flash_bgo = false,
    .p_callback     = NULL,
    .p_context      = NULL,
    .irq            = FSP_INVALID_VECTOR,
    .ipl            = BSP_IRQ_DISABLED,
    .err_irq        = FSP_INVALID_VECTOR,
    .err_ipl        = BSP_IRQ_DISABLED
};
/* Instance structure to use this module. */
const flash_instance_t g_mram0 =
{
    .p_ctrl        = &g_mram0_ctrl,
    .p_cfg         = &g_mram0_cfg,
    .p_api         = &g_flash_on_mram
};
dmac_instance_ctrl_t g_transfer0_ctrl;
transfer_info_t g_transfer0_info =
{
    .transfer_settings_u.transfer_settings_word_b.dest_addr_mode = TRANSFER_ADDR_MODE_INCREMENTED,
    .transfer_settings_u.transfer_settings_word_b.repeat_area    = TRANSFER_REPEAT_AREA_SOURCE,
    .transfer_settings_u.transfer_settings_word_b.irq            = TRANSFER_IRQ_END,
    .transfer_settings_u.transfer_settings_word_b.chain_mode     = TRANSFER_CHAIN_MODE_DISABLED,
    .transfer_settings_u.transfer_settings_word_b.src_addr_mode  = TRANSFER_ADDR_MODE_INCREMENTED,
    .transfer_settings_u.transfer_settings_word_b.size           = TRANSFER_SIZE_1_BYTE,
    .transfer_settings_u.transfer_settings_word_b.mode           = TRANSFER_MODE_BLOCK,
    .p_dest                                  = (void *) NULL,
    .p_src                                   = (void const *) NULL,
    .num_blocks                              = 1,
    .length                                  = 64,
};
const dmac_extended_cfg_t g_transfer0_extend =
{
    .offset                         = 0,
    .src_buffer_size                = 0,
#if defined(VECTOR_NUMBER_DMAC0_INT)
    .irq                            = VECTOR_NUMBER_DMAC0_INT,
#else
    .irq                            = FSP_INVALID_VECTOR,
#endif
    .ipl                            = (0),
    .channel                        = 0,
    .p_callback                     = NULL,
    .p_context                      = NULL,
    .activation_source              = (elc_event_t) 0, // Unused
    .irq_activation_source          = DMAC_SOFTWARE_TRIGGER,
    .interrupt_status_flag_retained = (0),
};
const transfer_cfg_t g_transfer0_cfg =
{
    .p_info              = &g_transfer0_info,
    .p_extend            = &g_transfer0_extend,
};
/* Instance structure to use this module. */
const transfer_instance_t g_transfer0 =
{
    .p_ctrl        = &g_transfer0_ctrl,
    .p_cfg         = &g_transfer0_cfg,
    .p_api         = &g_transfer_on_dmac
};

xspi_controller_instance_ctrl_t g_xspi0_ctrl;

static xspi_controller_timing_setting_t g_xspi0_timing_settings =
{
    .command_to_command_interval = XSPI_CONTROLLER_COMMAND_INTERVAL_CLOCKS_2,
    .cs_pullup_lag               = XSPI_CONTROLLER_COMMAND_CS_PULLUP_CLOCKS_NO_EXTENSION,
    .cs_pulldown_lead            = XSPI_CONTROLLER_COMMAND_CS_PULLDOWN_CLOCKS_NO_EXTENSION,
    .sdr_drive_timing            = XSPI_CONTROLLER_SDR_DRIVE_TIMING_BEFORE_CK,
    .sdr_sampling_edge           = XSPI_CONTROLLER_CK_EDGE_FALLING,
    .sdr_sampling_delay          = XSPI_CONTROLLER_SDR_SAMPLING_DELAY_NONE,
    .ddr_sampling_extension      = XSPI_CONTROLLER_DDR_SAMPLING_EXTENSION_NONE,
    .output_assert_delay         = XSPI_CONTROLLER_ASSERTION_DELAY_DISABLED,
};

static const spi_flash_erase_command_t g_xspi0_command_set_initial_erase_commands[] =
{
    { .command = 0x20, .size = 4096 },
    { .command = 0xD8, .size = 65536 },
    { .command = 0x60, .size = SPI_FLASH_ERASE_SIZE_CHIP_ERASE },
};
static const xspi_controller_table_t g_xspi0_command_set_initial_erase_table =
{
    .p_table = (void *) g_xspi0_command_set_initial_erase_commands,
    .length = sizeof(g_xspi0_command_set_initial_erase_commands)/sizeof(g_xspi0_command_set_initial_erase_commands[0]),
};

static const spi_flash_erase_command_t g_xspi0_command_set_high_speed_erase_commands[] =
{
    { .command = 0x21DE, .size = 4096 },
    { .command = 0xDC23, .size = 65536 },
    { .command = 0x609F, .size = SPI_FLASH_ERASE_SIZE_CHIP_ERASE },
};
static const xspi_controller_table_t g_xspi0_command_set_high_speed_erase_table =
{
    .p_table = (void *) g_xspi0_command_set_high_speed_erase_commands,
    .length = sizeof(g_xspi0_command_set_high_speed_erase_commands)/sizeof(g_xspi0_command_set_high_speed_erase_commands[0]),
};

static const xspi_controller_command_set_t g_xspi0_command_set_table[] =
{
    {
        .protocol = SPI_FLASH_PROTOCOL_1S_1S_1S,
        .frame_format = XSPI_CONTROLLER_FRAME_FORMAT_STANDARD,
        .address_mode = XSPI_CONTROLLER_ADDRESS_MODE_NORMAL,
        .latency_mode = XSPI_CONTROLLER_LATENCY_MODE_FIXED,
        .command_bytes = XSPI_CONTROLLER_COMMAND_BYTES_1,
        .address_bytes = SPI_FLASH_ADDRESS_BYTES_3,
        .address_msb_mask = 0x80,
        .write_data_mask = XSPI_CONTROLLER_WRITE_DATA_MASK_DISABLE,
        .status_needs_address =  false,
        .status_address = 0U,
        .status_address_bytes = (spi_flash_address_bytes_t) 0U,
        .p_erase_commands = &g_xspi0_command_set_initial_erase_table,
        .read_command = 0x03,
        .read_dummy_cycles = 0,
        .program_command = 0x02,
        .program_dummy_cycles = 0,
        .row_load_command = 0x00,
        .row_load_dummy_cycles = 0,
        .row_store_command = 0x00,
        .row_store_dummy_cycles = 0,
        .write_enable_command = 0x06,
        .status_command = 0x05,
        .status_dummy_cycles = 0,
    },
    {
        .protocol = SPI_FLASH_PROTOCOL_8D_8D_8D,
        .frame_format = XSPI_CONTROLLER_FRAME_FORMAT_XSPI_PROFILE_1,
        .address_mode = XSPI_CONTROLLER_ADDRESS_MODE_NORMAL,
        .latency_mode = XSPI_CONTROLLER_LATENCY_MODE_FIXED,
        .command_bytes = XSPI_CONTROLLER_COMMAND_BYTES_2,
        .address_bytes = SPI_FLASH_ADDRESS_BYTES_4,
        .address_msb_mask = 0x80,
        .write_data_mask = XSPI_CONTROLLER_WRITE_DATA_MASK_DISABLE,
        .status_needs_address =  true,
        .status_address = 0x00,
        .status_address_bytes = SPI_FLASH_ADDRESS_BYTES_4,
        .p_erase_commands = &g_xspi0_command_set_high_speed_erase_table,
        .read_command = 0xEE11,
        .read_dummy_cycles = 20,
        .program_command = 0x12ED,
        .program_dummy_cycles = 0,
        .row_load_command = 0x0000,
        .row_load_dummy_cycles = 0,
        .row_store_command = 0x0000,
        .row_store_dummy_cycles = 0,
        .write_enable_command = 0x06F9,
        .status_command = 0x05FA,
        .status_dummy_cycles = 4,
    }
};

static const xspi_controller_table_t g_xspi0_command_set =
{
    .p_table = (void *) g_xspi0_command_set_table,
    .length = 2
};

#if XSPI_CONTROLLER_CFG_DOTF_SUPPORT_ENABLE
extern uint8_t g_xspi_controller_dotf_iv[];
extern uint8_t g_xspi_controller_dotf_key[];

static xspi_controller_dotf_cfg_t g_xspi_controller_dotf_cfg=
{
    .key_type       = XSPI_CONTROLLER_DOTF_AES_KEY_TYPE_128,
    .format         = XSPI_CONTROLLER_DOTF_KEY_FORMAT_PLAINTEXT,
    .p_start_addr   = (uint32_t *)0x20000000,
    .p_end_addr     = (uint32_t *)0x20001FFF,
    .p_key          = (uint32_t *)g_xspi_controller_dotf_key,
    .p_iv           = (uint32_t *)g_xspi_controller_dotf_iv,
};
#endif

static const xspi_controller_extended_cfg_t g_xspi0_extended_cfg =
{
    .xspi_controller_unit                             = 0,
    .channel                                 = (xspi_controller_device_number_t) 0,
    .p_timing_settings                       = &g_xspi0_timing_settings,
    .p_xspi_command_set                      = &g_xspi0_command_set,
    .data_latch_delay_clocks                 = XSPI_CONTROLLER_DS_TIMING_DELAY_NONE,
    .p_autocalibration_preamble_pattern_addr = (uint8_t *) 0,
#if XSPI_CONTROLLER_CFG_DMAC_SUPPORT_ENABLE
    .p_lower_lvl_transfer                    = &g_transfer0,
#endif
#if XSPI_CONTROLLER_CFG_DOTF_SUPPORT_ENABLE
    .p_dotf_cfg                              = &g_xspi_controller_dotf_cfg,
#endif
};
const spi_flash_cfg_t g_xspi0_cfg =
{
    .spi_protocol                = SPI_FLASH_PROTOCOL_1S_1S_1S,
    .read_mode                   = SPI_FLASH_READ_MODE_STANDARD, /* Unused by XSPI_CONTROLLER */
    .address_bytes               = SPI_FLASH_ADDRESS_BYTES_3,
    .dummy_clocks                = SPI_FLASH_DUMMY_CLOCKS_DEFAULT, /* Unused by XSPI_CONTROLLER */
    .page_program_address_lines  = (spi_flash_data_lines_t) 0U, /* Unused by XSPI_CONTROLLER */
    .page_size_bytes             = 64,
    .write_status_bit            = 0,
    .write_enable_bit            = 1,
    .page_program_command        = 0, /* XSPI_CONTROLLER uses command sets. See g_xspi0_command_set. */
    .write_enable_command        = 0, /* XSPI_CONTROLLER uses command sets. See g_xspi0_command_set. */
    .status_command              = 0, /* XSPI_CONTROLLER uses command sets. See g_xspi0_command_set. */
    .read_command                = 0, /* XSPI_CONTROLLER uses command sets. See g_xspi0_command_set. */
#if XSPI_CONTROLLER_CFG_XIP_SUPPORT_ENABLE
    .xip_enter_command           = 0,
    .xip_exit_command            = 0,
#else
    .xip_enter_command           = 0U,
    .xip_exit_command            = 0U,
#endif
    /* XSPI_CONTROLLER uses command sets, this is kept for backwards compatibility. See g_xspi0_command_set. */
    .erase_command_list_length   = sizeof(g_xspi0_command_set_initial_erase_commands)/sizeof(g_xspi0_command_set_initial_erase_commands[0]),
    .p_erase_command_list        = g_xspi0_command_set_initial_erase_commands,
    .p_extend                    = &g_xspi0_extended_cfg,
};

/** This structure encompasses everything that is needed to use an instance of this interface. */
const spi_flash_instance_t g_xspi0 =
{
    .p_ctrl = &g_xspi0_ctrl,
    .p_cfg =  &g_xspi0_cfg,
    .p_api =  &g_xspi_controller_on_spi_flash,
};

#if defined XSPI_CONTROLLER_CFG_DOTF_PROTECTED_MODE_SUPPORT_ENABLE
rsip_instance_t const * const gp_rsip_instance = &FSP_NOT_DEFINED;
#endif
rm_littlefs_spi_flash_instance_ctrl_t g_rm_littlefs0_ctrl;

#ifdef LFS_NO_MALLOC
static uint8_t g_rm_littlefs0_read[64];
static uint8_t g_rm_littlefs0_prog[64];
static uint8_t g_rm_littlefs0_lookahead[16];
#endif

struct lfs g_rm_littlefs0_lfs;

#define FSP_NOT_DEFINED 0xFFFFFFFF

#if (FSP_NOT_DEFINED != g_xspi0)
#define G_RM_LITTLEFS0_SECTOR_SIZE (4096)
#elif (FSP_NOT_DEFINED != FSP_NOT_DEFINED)
#define G_RM_LITTLEFS0_SECTOR_SIZE (4096)
#endif

const struct lfs_config g_rm_littlefs0_lfs_cfg =
{
    .context = &g_rm_littlefs0_ctrl,
    .read    = &rm_littlefs_spi_flash_read,
    .prog    = &rm_littlefs_spi_flash_write,
    .erase   = &rm_littlefs_spi_flash_erase,
    .sync    = &rm_littlefs_spi_flash_sync,
    .read_size      = 1,
    .prog_size      = 64,
    .block_size     = G_RM_LITTLEFS0_SECTOR_SIZE,
    .block_count    = (33554432/G_RM_LITTLEFS0_SECTOR_SIZE),
    .block_cycles   = 1024,
    .cache_size     = 64,
    .lookahead_size = 16,
#ifdef LFS_NO_MALLOC
    .read_buffer = (void *) g_rm_littlefs0_read,
    .prog_buffer = (void *) g_rm_littlefs0_prog,
    .lookahead_buffer = (void *) g_rm_littlefs0_lookahead,
#endif
#ifdef LFS_THREADSAFE
    .lock   = &rm_littlefs_spi_flash_lock,
    .unlock = &rm_littlefs_spi_flash_unlock,
#endif
};

const rm_littlefs_spi_flash_cfg_t g_rm_littlefs0_ext_cfg =
{
#if (FSP_NOT_DEFINED != g_xspi0)
    .p_lower_lvl        = &g_xspi0,
    .base_address       = BSP_FEATURE_XSPI_CONTROLLER_UNIT_0_DEVICE_0_START_ADDRESS,
#elif (FSP_NOT_DEFINED != FSP_NOT_DEFINED)
    .p_lower_lvl        = &FSP_NOT_DEFINED,
    .base_address       = BSP_FEATURE_XSPI_CONTROLLER_UNIT_FSP_NOT_DEFINED_DEVICE_FSP_NOT_DEFINED_START_ADDRESS,
#endif
    .address_offset     = 0,
    .size               = 33554432,
    .poll_status_count  = 0xFFFFFFFF,
    .p_context          = NULL,
    .p_callback         = NULL
};
#undef FSP_NOT_DEFINED

const rm_littlefs_cfg_t g_rm_littlefs0_cfg =
{
    .p_lfs_cfg    = &g_rm_littlefs0_lfs_cfg,
    .p_extend     = &g_rm_littlefs0_ext_cfg
};

/* Instance structure to use this module. */
const rm_littlefs_instance_t g_rm_littlefs0 =
{
    .p_ctrl        = &g_rm_littlefs0_ctrl,
    .p_cfg         = &g_rm_littlefs0_cfg,
    .p_api         = &g_rm_littlefs_on_flash,
};
cmt_instance_ctrl_t g_timer0_ctrl;
const timer_cfg_t g_timer0_cfg =
{
    .mode                = TIMER_MODE_PERIODIC,
    /* Actual period: 0.001 seconds. */ .period_counts = (uint32_t) 0x249f, .source_div = (timer_source_div_t)3,
    .channel             = 0,
    .p_callback          = rm_lwip_sys_baremetal_timer_callback,
    .p_context           = NULL,
    .p_extend            = NULL,
    .cycle_end_ipl       = (2),
#if defined(VECTOR_NUMBER_CMT0_CMI)
    .cycle_end_irq       = VECTOR_NUMBER_CMT0_CMI,
#else
    .cycle_end_irq = FSP_INVALID_VECTOR,
#endif
};
/* Instance structure to use this module. */
const timer_instance_t g_timer0 =
{
    .p_ctrl        = &g_timer0_ctrl,
    .p_cfg         = &g_timer0_cfg,
    .p_api         = &g_timer_on_cmt
};
rm_lwip_sys_baremetal_ctrl_t lwip_sys_baremetal_ctrl;
rm_lwip_sys_baremetal_cfg_t  lwip_sys_baremetal_cfg =
{
    .p_timer_instance = &g_timer0
};

rm_lwip_sys_baremetal_instance_t lwip_sys_baremetal_instance =
{
    .p_ctrl = &lwip_sys_baremetal_ctrl,
    .p_cfg  = &lwip_sys_baremetal_cfg
};

rm_lwip_sys_baremetal_instance_t * rm_lwip_sys_baremetal_set_instance(void)
{
    return &lwip_sys_baremetal_instance;
}
const ether_phy_lsi_cfg_t g_rmac_phy_lsi0 =
{
    .address           = 0,
    .type              = ETHER_PHY_LSI_TYPE_KIT_COMPONENT,
    .tx_clk_delay      = ETHER_PHY_LSI_TX_CLK_DELAY_DEFAULT,
    .rx_clk_delay      = ETHER_PHY_LSI_RX_CLK_DELAY_DEFAULT,
};
rmac_phy_instance_ctrl_t g_rmac_phy0_ctrl;
#define FSP_NOT_DEFINED (1)
const rmac_phy_extended_cfg_t g_rmac_phy0_extended_cfg =
{
    .p_target_init                     = NULL,
    .p_target_link_partner_ability_get = NULL,
    .frame_format                      = RMAC_PHY_FRAME_FORMAT_MDIO,
    .mdc_clock_rate                    = 2500000,
    .mdio_hold_time                    = 1,
    .mdio_capture_time                 = 1,
    .p_phy_lsi_cfg_list = {
#if (FSP_NOT_DEFINED != g_rmac_phy_lsi0)
    	&g_rmac_phy_lsi0,
#else
    	NULL,
#endif
#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
#if (FSP_NOT_DEFINED != FSP_NOT_DEFINED)
    	&FSP_NOT_DEFINED,
#else
    	NULL,
#endif
#endif
    },
    .default_phy_lsi_cfg_index = 0,
#if BSP_FEATURE_ESWM_SUPPORT_FRAME_PREEMPTION
    .frame_preemption_enable = false,
    .frame_preemption_verification_interval = 10,
#endif
    .easi_irq =
    {
    #if defined(VECTOR_NUMBER_ETHER_EASI0)
        VECTOR_NUMBER_ETHER_EASI0,
    #else
        FSP_INVALID_VECTOR,
    #endif
#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
    #if defined(VECTOR_NUMBER_ETHER_EASI1)
        VECTOR_NUMBER_ETHER_EASI1,
    #else
        FSP_INVALID_VECTOR,
    #endif
#endif
    },
    .easi_ipl =
    {
        (0),
#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
        (0),
#endif
    },
    .p_callback = NULL,
    .p_context = NULL,
};
#undef FSP_NOT_DEFINED

const ether_phy_cfg_t g_rmac_phy0_cfg =
{

    .channel                   = 0,
    .phy_reset_wait_time       = 0x00020000,
    .mii_bit_access_wait_time  = 0,
    .flow_control              = ETHER_PHY_FLOW_CONTROL_DISABLE,
    .mii_type                  = ETHER_PHY_MII_TYPE_MII,
    .p_context                 = NULL,
    .p_extend                  = &g_rmac_phy0_extended_cfg,

};
/* Instance structure to use this module. */
const ether_phy_instance_t g_rmac_phy0 =
{
    .p_ctrl        = &g_rmac_phy0_ctrl,
    .p_cfg         = &g_rmac_phy0_cfg,
    .p_api         = &g_ether_phy_on_rmac_phy
};
layer3_switch_instance_ctrl_t g_layer3_switch0_ctrl;

uint8_t g_layer3_switch0_mac_address_port0[6] = { 0x02,0x52,0x58,0x74,0x4D,0x01 };

#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
 uint8_t g_layer3_switch0_mac_address_port1[6] = { 0x00,0x11,0x22,0x33,0x44,0x55 };
#endif

#if BSP_FEATURE_ESWM_SUPPORT_L2_L3_FORWARDING
 layer3_switch_l3_filter_t g_layer3_switch0_l3_filter_list[10];
#endif

#define FSP_NOT_DEFINED (1)
#if BSP_FEATURE_ESWM_SUPPORT_CBS
layer3_switch_cbs_cfg_t p_cbs_cfg_list_port0 =
{
    .band_width_list =
    {
        0, 0,
        0, 0,
        0, 0,
        0, 0
    },
    .max_burst_num_list =
    {
        0, 0,
        0, 0,
        0, 0,
        0, 0
    },
};
layer3_switch_cbs_cfg_t p_cbs_cfg_list_port1 =
{
    .band_width_list =
    {
        0, 0,
        0, 0,
        0, 0,
        0, 0
    },
    .max_burst_num_list =
    {
        0, 0,
        0, 0,
        0, 0,
        0, 0
    },
};
#endif

layer3_switch_port_cfg_t g_layer3_switch0_port0_cfg =
{
#if BSP_FEATURE_ESWM_SUPPORT_CBS
    .p_cbs_cfg = &p_cbs_cfg_list_port0,
#else
    .p_cbs_cfg = NULL,
#endif
    .forwarding_to_cpu_enable = true,
    .p_mac_address = g_layer3_switch0_mac_address_port0,
    .p_callback = NULL,
    .p_callback_memory = NULL,
    .p_context = NULL,
};

#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
layer3_switch_port_cfg_t g_layer3_switch0_port1_cfg =
{
    .p_cbs_cfg = &p_cbs_cfg_list_port1,
    .forwarding_to_cpu_enable = true,
    .p_mac_address = g_layer3_switch0_mac_address_port1,
    .p_callback = NULL,
    .p_callback_memory = NULL,
    .p_context = NULL,
};
#endif

const layer3_switch_extended_cfg_t g_layer3_switch0_extended_cfg =
{
    .p_ether_phy_instances =
    {
    #if (FSP_NOT_DEFINED != g_rmac_phy0)
        &g_rmac_phy0,
    #else
        NULL,
    #endif
#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
    #if (FSP_NOT_DEFINED != FSP_NOT_DEFINED)
        &FSP_NOT_DEFINED,
    #else
        NULL,
    #endif
#endif
    },
    .fowarding_target_port_masks =
    {
        (LAYER3_SWITCH_PORT_BITMASK_PORT2 |  0U),
#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
        (LAYER3_SWITCH_PORT_BITMASK_PORT2 |  0U),
#endif
        ( 0U),
    },

#if BSP_FEATURE_ESWM_SUPPORT_FRAME_PREEMPTION
    .ipv_queue_preemptable_bitmask =
    {
        ( 0U),
        ( 0U),
    },
    .frame_preemption_fragment_size =
    {
    	LAYER3_SWITCH_PREEMPTABLE_FRAME_FRAGMENT_SIZE_64BYTE,
    	LAYER3_SWITCH_PREEMPTABLE_FRAME_FRAGMENT_SIZE_64BYTE,
    },
#endif
    .p_mac_addresses =
    {
        g_layer3_switch0_mac_address_port0,
#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
        g_layer3_switch0_mac_address_port1
#endif
    },
    .ipv_queue_depth_list =
    {
        {
            64, 64,
            64, 64,
            64, 64,
            64, 64
        },
#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
        {
            64, 64,
            64, 64,
            64, 64,
            64, 64
        }
#endif
    },

    .p_port_cfg_list =
    {
        &g_layer3_switch0_port0_cfg,
#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
        &g_layer3_switch0_port1_cfg
#endif
    },

#if BSP_FEATURE_ESWM_SUPPORT_L2_L3_FORWARDING
    .l3_filter_list = g_layer3_switch0_l3_filter_list,
    .l3_filter_list_length = 10,
#endif

    .etha_error_irq_port_0 =
    #if defined(VECTOR_NUMBER_ETHER_EAEI0)
    VECTOR_NUMBER_ETHER_EAEI0,
    #else
        FSP_INVALID_VECTOR,
    #endif

    .etha_error_irq_port_1 =
#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
    #if defined(VECTOR_NUMBER_ETHER_EAEI1)
    VECTOR_NUMBER_ETHER_EAEI1,
    #else
        FSP_INVALID_VECTOR,
    #endif
#else
        FSP_INVALID_VECTOR,
#endif

    .etha_error_ipl_port_0 = (2),

#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
    .etha_error_ipl_port_1 = (2),
#endif

    .p_gptp_instance =
#if (FSP_NOT_DEFINED != FSP_NOT_DEFINED)
    &FSP_NOT_DEFINED,
#else
        NULL,
#endif

    .gptp_timer_numbers =
    {
        0,
#if BSP_FEATURE_ESWM_GPTP_TIMER_NUM > 1
        1
#endif
    },
};

#undef FSP_NOT_DEFINED

const ether_switch_cfg_t g_layer3_switch0_cfg =
{
    .channel        = 0,

#if defined(VECTOR_NUMBER_ETHER_GWDI0)
    .irq            = VECTOR_NUMBER_ETHER_GWDI0,
#else
    .irq            = FSP_INVALID_VECTOR,
#endif

    .ipl            = (2),

    .p_callback     = NULL,
    .p_context      = NULL,
    .p_extend       = &g_layer3_switch0_extended_cfg,
};

/* Instance structure to use this module. */
const ether_switch_instance_t g_layer3_switch0 =
{
    .p_ctrl        = &g_layer3_switch0_ctrl,
    .p_cfg         = &g_layer3_switch0_cfg,
    .p_api         = &g_ether_switch_on_layer3_switch
};
rmac_instance_ctrl_t g_ether0_ctrl;
            static rmac_buffer_node_t g_ether0_buffer_node_list[24];

            uint8_t g_ether0_mac_address[6] = { 0x02,0x52,0x58,0x74,0x4D,0x01 };

            layer3_switch_ts_reception_process_descriptor_t g_ether0_ts_descriptor_array0[8];rmac_queue_info_t g_ether0_ts_queue[1] =
 {
{ .queue_cfg={.array_length          = 8,
.p_descriptor_array    = NULL,
.p_ts_descriptor_array = g_ether0_ts_descriptor_array0,
.ports                 = (1 << 0),
.type                  = LAYER3_SWITCH_QUEUE_TYPE_TX,
.write_back_mode       = LAYER3_SWITCH_WRITE_BACK_MODE_FULL,
.descriptor_format     = LAYER3_SWITCH_DISCRIPTOR_FORMTAT_TX_TIMESTAMP,
.rx_timestamp_storage  = LAYER3_SWITCH_RX_TIMESTAMP_STORAGE_DISABLE,
}},
};
            layer3_switch_descriptor_t           g_ether0_tx_descriptor_array0[3+1];layer3_switch_descriptor_t           g_ether0_tx_descriptor_array1[3+1];rmac_queue_info_t g_ether0_tx_queue_list[2] =
 {
{ .queue_cfg={.array_length       = 3+1,
.p_descriptor_array = g_ether0_tx_descriptor_array0,
.p_ts_descriptor_array = NULL,
.ports              = (1 << 0 ),
.type               = LAYER3_SWITCH_QUEUE_TYPE_TX,
.write_back_mode    = LAYER3_SWITCH_WRITE_BACK_MODE_FULL,
.descriptor_format  = LAYER3_SWITCH_DISCRIPTOR_FORMTAT_EXTENDED,
.rx_timestamp_storage = LAYER3_SWITCH_RX_TIMESTAMP_STORAGE_DISABLE,
}},
{ .queue_cfg={.array_length       = 3+1,
.p_descriptor_array = g_ether0_tx_descriptor_array1,
.p_ts_descriptor_array = NULL,
.ports              = (1 << 0 ),
.type               = LAYER3_SWITCH_QUEUE_TYPE_TX,
.write_back_mode    = LAYER3_SWITCH_WRITE_BACK_MODE_FULL,
.descriptor_format  = LAYER3_SWITCH_DISCRIPTOR_FORMTAT_EXTENDED,
.rx_timestamp_storage = LAYER3_SWITCH_RX_TIMESTAMP_STORAGE_DISABLE,
}},
};
            layer3_switch_descriptor_t           g_ether0_rx_descriptor_array0[3+1];layer3_switch_descriptor_t           g_ether0_rx_descriptor_array1[3+1];rmac_queue_info_t g_ether0_rx_queue_list[2] =
 {
{ .queue_cfg={.array_length       = 3+1,
.p_descriptor_array = g_ether0_rx_descriptor_array0,
.p_ts_descriptor_array = NULL,
.ports              = (1 << 0) | (0x0),
.type               = LAYER3_SWITCH_QUEUE_TYPE_RX,
.write_back_mode    = LAYER3_SWITCH_WRITE_BACK_MODE_FULL,
.descriptor_format  = LAYER3_SWITCH_DISCRIPTOR_FORMTAT_EXTENDED,
#if LAYER3_SWITCH_CFG_GPTP_ENABLE
.rx_timestamp_storage = LAYER3_SWITCH_RX_TIMESTAMP_STORAGE_ENABLE,
#else
.rx_timestamp_storage = LAYER3_SWITCH_RX_TIMESTAMP_STORAGE_DISABLE,
#endif
}},
{ .queue_cfg={.array_length       = 3+1,
.p_descriptor_array = g_ether0_rx_descriptor_array1,
.p_ts_descriptor_array = NULL,
.ports              = (1 << 0) | (0x0),
.type               = LAYER3_SWITCH_QUEUE_TYPE_RX,
.write_back_mode    = LAYER3_SWITCH_WRITE_BACK_MODE_FULL,
.descriptor_format  = LAYER3_SWITCH_DISCRIPTOR_FORMTAT_EXTENDED,
#if LAYER3_SWITCH_CFG_GPTP_ENABLE
.rx_timestamp_storage = LAYER3_SWITCH_RX_TIMESTAMP_STORAGE_ENABLE,
#else
.rx_timestamp_storage = LAYER3_SWITCH_RX_TIMESTAMP_STORAGE_DISABLE,
#endif
}},
};

            const rmac_extended_cfg_t g_ether0_extended_cfg_t =
            {
                .p_ether_switch      = &g_layer3_switch0,
                .tx_queue_num        = 2,
                .rx_queue_num        = 2,

                .p_ts_queue          = g_ether0_ts_queue,
                .p_tx_queue_list     = g_ether0_tx_queue_list,
                .p_rx_queue_list     = g_ether0_rx_queue_list,
#if defined(VECTOR_NUMBER_ETHER_RMPI0)
                .rmpi_irq                = VECTOR_NUMBER_ETHER_RMPI0,
#else
                .rmpi_irq                = FSP_INVALID_VECTOR,
#endif
                .rmpi_ipl                = (0),
                .p_buffer_node_list      = g_ether0_buffer_node_list,
                .buffer_node_num         = 24,
                .transmission_descriptor_format       = RMAC_TRANSMISSION_DESCRIPTOR_FORMAT_DIRECT,
            };
            uint8_t g_ether0_ether_buffer0[1536];
uint8_t g_ether0_ether_buffer1[1536];
uint8_t g_ether0_ether_buffer2[1536];
uint8_t g_ether0_ether_buffer3[1536];
uint8_t g_ether0_ether_buffer4[1536];
uint8_t g_ether0_ether_buffer5[1536];
uint8_t g_ether0_ether_buffer6[1536];
uint8_t g_ether0_ether_buffer7[1536];
uint8_t g_ether0_ether_buffer8[1536];
uint8_t g_ether0_ether_buffer9[1536];
uint8_t g_ether0_ether_buffer10[1536];
uint8_t g_ether0_ether_buffer11[1536];
uint8_t g_ether0_ether_buffer12[1536];
uint8_t g_ether0_ether_buffer13[1536];
uint8_t g_ether0_ether_buffer14[1536];
uint8_t g_ether0_ether_buffer15[1536];
uint8_t g_ether0_ether_buffer16[1536];
uint8_t g_ether0_ether_buffer17[1536];
uint8_t g_ether0_ether_buffer18[1536];
uint8_t g_ether0_ether_buffer19[1536];
uint8_t g_ether0_ether_buffer20[1536];
uint8_t g_ether0_ether_buffer21[1536];
uint8_t g_ether0_ether_buffer22[1536];
uint8_t g_ether0_ether_buffer23[1536];

            uint8_t *pp_g_ether0_ether_buffers[24] = {
(uint8_t *) &g_ether0_ether_buffer0[0],
(uint8_t *) &g_ether0_ether_buffer1[0],
(uint8_t *) &g_ether0_ether_buffer2[0],
(uint8_t *) &g_ether0_ether_buffer3[0],
(uint8_t *) &g_ether0_ether_buffer4[0],
(uint8_t *) &g_ether0_ether_buffer5[0],
(uint8_t *) &g_ether0_ether_buffer6[0],
(uint8_t *) &g_ether0_ether_buffer7[0],
(uint8_t *) &g_ether0_ether_buffer8[0],
(uint8_t *) &g_ether0_ether_buffer9[0],
(uint8_t *) &g_ether0_ether_buffer10[0],
(uint8_t *) &g_ether0_ether_buffer11[0],
(uint8_t *) &g_ether0_ether_buffer12[0],
(uint8_t *) &g_ether0_ether_buffer13[0],
(uint8_t *) &g_ether0_ether_buffer14[0],
(uint8_t *) &g_ether0_ether_buffer15[0],
(uint8_t *) &g_ether0_ether_buffer16[0],
(uint8_t *) &g_ether0_ether_buffer17[0],
(uint8_t *) &g_ether0_ether_buffer18[0],
(uint8_t *) &g_ether0_ether_buffer19[0],
(uint8_t *) &g_ether0_ether_buffer20[0],
(uint8_t *) &g_ether0_ether_buffer21[0],
(uint8_t *) &g_ether0_ether_buffer22[0],
(uint8_t *) &g_ether0_ether_buffer23[0],
};
            const ether_cfg_t g_ether0_cfg =
            {
                .channel            = 0,
                .zerocopy           = ETHER_ZEROCOPY_DISABLE,
                .multicast          = ETHER_MULTICAST_ENABLE,
                .promiscuous        = ETHER_PROMISCUOUS_DISABLE,
                .flow_control       = ETHER_FLOW_CONTROL_DISABLE,
                .padding            = ETHER_PADDING_DISABLE,
                .padding_offset     = 0,
                .broadcast_filter   = 0,
                .p_mac_address      = g_ether0_mac_address,

                .num_tx_descriptors = 12,
                .num_rx_descriptors = 12,

                .pp_ether_buffers   = pp_g_ether0_ether_buffers,

                .ether_buffer_size  = 1536,

                .irq                = FSP_INVALID_VECTOR,

                .p_callback         = rm_lwip_ether_callback,
                .p_context          = &g_lwip_ether0_instance,
                .p_extend           = &g_ether0_extended_cfg_t,
            };

/* Instance structure to use this module. */
const ether_instance_t g_ether0 =
{
    .p_ctrl        = &g_ether0_ctrl,
    .p_cfg         = &g_ether0_cfg,
    .p_api         = &g_ether_on_rmac,
};
/* RX buffers. */
        LWIP_MEMPOOL_DECLARE(g_lwip_ether0_pbuf,  10, sizeof(rm_lwip_rx_pbuf_t), "RX PBUF pool");
        LWIP_MEMPOOL_DECLARE(g_lwip_ether0_rx_buffers,  10, 1514, "RX buffers pool");
        rm_lwip_ether_ctrl_t g_lwip_ether0_ctrl;

        rm_lwip_ether_cfg_t g_lwip_ether0_cfg =
        {
            .p_ether_instance       = (ether_instance_t *)(&g_ether0),
            .flags                  = NETIF_FLAG_BROADCAST | NETIF_FLAG_ETHARP |  0U,
            .mtu                    = 1500,
            .link_check_interval    = 100,
            .p_rx_buffers_mempool   = &memp_g_lwip_ether0_rx_buffers,
            .p_rx_pbuf_mempool      = &memp_g_lwip_ether0_pbuf,
            .input_thread_stacksize = 1024,
            .input_thread_priority  = 4,
        };

        rm_lwip_ether_instance_t g_lwip_ether0_instance =
        {
            .p_ctrl = &g_lwip_ether0_ctrl,
            .p_cfg = &g_lwip_ether0_cfg,
        };
ioport_instance_ctrl_t g_ioport_ctrl;
const ioport_instance_t g_ioport =
        {
            .p_api = &g_ioport_on_ioport,
            .p_ctrl = &g_ioport_ctrl,
            .p_cfg = &g_bsp_pin_cfg,
        };

void g_common_init(void) {
}
