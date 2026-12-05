/* generated common header file - do not edit */
#ifndef COMMON_DATA_H_
#define COMMON_DATA_H_
#include <stdint.h>
#include "bsp_api.h"
#include "r_mram.h"
#include "r_flash_api.h"
#include "r_dmac.h"
#include "r_transfer_api.h"
#include "r_xspi_controller.h"
#include "r_spi_flash_api.h"
#include "rm_littlefs_api.h"
#include "rm_littlefs_spi_flash.h"
#include "lfs_util.h"
#include "lfs_util.h"
#include "r_cmt.h"
#include "r_timer_api.h"
#include "rm_lwip_sys_baremetal.h"
#include "r_rmac_phy.h"
#include "r_ether_phy_api.h"
#include "r_layer3_switch.h"
#include "r_ether_api.h"
#include "r_rmac.h"
#include "rm_lwip_ether.h"
#include "r_ioport.h"
#include "bsp_pin_cfg.h"
FSP_HEADER
/* Flash on MRAM Instance */
extern const flash_instance_t g_mram0;

/** Access the MRAM instance using these structures when calling API functions directly (::p_api is not used). */
extern mram_instance_ctrl_t g_mram0_ctrl;
extern const flash_cfg_t g_mram0_cfg;
/* Transfer on DMAC Instance. */
extern const transfer_instance_t g_transfer0;

/** Access the DMAC instance using these structures when calling API functions directly (::p_api is not used). */
extern dmac_instance_ctrl_t g_transfer0_ctrl;
extern const transfer_cfg_t g_transfer0_cfg;

#ifndef NULL
void NULL(transfer_callback_args_t * p_args);
#endif
#if XSPI_CONTROLLER_CFG_DMAC_SUPPORT_ENABLE
    #include "r_dmac.h"
#endif
#if XSPI_CONTROLLER_CFG_DOTF_SUPPORT_ENABLE
 #if !defined(XSPI_CONTROLLER_CFG_DOTF_PROTECTED_MODE_SUPPORT_ENABLE)
    #include "r_sce_if.h"
 #endif
#endif

extern const spi_flash_instance_t g_xspi0;
extern xspi_controller_instance_ctrl_t g_xspi0_ctrl;
extern const spi_flash_cfg_t g_xspi0_cfg;
/** LittleFS on Flash Instance. */
        extern const rm_littlefs_instance_t g_rm_littlefs0;
        extern rm_littlefs_spi_flash_instance_ctrl_t g_rm_littlefs0_ctrl;
        extern const rm_littlefs_cfg_t g_rm_littlefs0_cfg;

        extern struct lfs g_rm_littlefs0_lfs;
        extern const struct lfs_config g_rm_littlefs0_lfs_cfg;

#ifndef NULL
void NULL(rm_littlefs_spi_flash_callback_args_t * p_args);
#endif

/** Timer on CMT Instance. */
extern const timer_instance_t g_timer0;

/** Access the CMT instance using these structures when calling API functions directly (::p_api is not used). */
extern cmt_instance_ctrl_t g_timer0_ctrl;
extern const timer_cfg_t g_timer0_cfg;

#ifndef rm_lwip_sys_baremetal_timer_callback
void rm_lwip_sys_baremetal_timer_callback(timer_callback_args_t * p_args);
#endif
/* Setup function for timer of lwIP bare-metal layer.  */
rm_lwip_sys_baremetal_instance_t * rm_lwip_sys_baremetal_set_instance(void);
#ifndef ETHER_PHY_LSI_TYPE_KIT_COMPONENT
  #define ETHER_PHY_LSI_TYPE_KIT_COMPONENT ETHER_PHY_LSI_TYPE_DEFAULT
#endif

#ifndef NULL
void NULL(rmac_phy_instance_ctrl_t * p_instance_ctrl);
#endif

#ifndef NULL
bool NULL(rmac_phy_instance_ctrl_t * p_instance_ctrl, uint32_t line_speed_duplex);
#endif

/** ETHER_PHY on RMAC_PHY Instance. */
extern const ether_phy_instance_t g_rmac_phy0;

/** Access the Ethernet PHY instance using these structures when calling API functions directly (::p_api is not used). */
extern rmac_phy_instance_ctrl_t g_rmac_phy0_ctrl;
extern const ether_phy_cfg_t g_rmac_phy0_cfg;
extern const rmac_phy_extended_cfg_t g_rmac_phy0_extended_cfg;

#ifndef NULL
void NULL(ether_phy_callback_args_t * p_args);
#endif
#ifndef NULL
void NULL(ether_switch_callback_args_t * p_args);
#endif
#ifndef NULL
void NULL(ether_switch_callback_args_t * p_args);
#endif

#if BSP_FEATURE_ETHER_NUM_CHANNELS > 1
#ifndef NULL
void NULL(ether_switch_callback_args_t * p_args);
#endif
#endif

/** Ethernet Switch on Layer3 Switch Instance. */
extern const ether_switch_instance_t g_layer3_switch0;

/** Access the Layer3 Switch instance using these structures when calling API functions directly (::p_api is not used). */
extern layer3_switch_instance_ctrl_t g_layer3_switch0_ctrl;
extern const ether_switch_cfg_t g_layer3_switch0_cfg;
/** Ether on RMAC Instance. */
extern const ether_instance_t g_ether0;

/** Access the RMAC instance using these structures when calling API functions directly (::p_api is not used). */
extern rmac_instance_ctrl_t g_ether0_ctrl;
extern const ether_cfg_t g_ether0_cfg;

#ifndef rm_lwip_ether_callback
void rm_lwip_ether_callback(ether_callback_args_t * p_args);
#endif
/* Instance for lwIP Ethernet Driver */
extern rm_lwip_ether_instance_t g_lwip_ether0_instance;
extern rm_lwip_ether_ctrl_t g_lwip_ether0_ctrl;
extern rm_lwip_ether_cfg_t g_lwip_ether0_cfg;
#define IOPORT_CFG_NAME g_bsp_pin_cfg
#define IOPORT_CFG_OPEN R_IOPORT_Open
#define IOPORT_CFG_CTRL g_ioport_ctrl

/* IOPORT Instance */
extern const ioport_instance_t g_ioport;

/* IOPORT control structure. */
extern ioport_instance_ctrl_t g_ioport_ctrl;
void g_common_init(void);
FSP_FOOTER
#endif /* COMMON_DATA_H_ */
