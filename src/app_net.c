#include "hal_data.h"
#include "lwip/init.h"
#include "lwip/netif.h"
#include "lwip/timeouts.h"
#include "app_config.h"
#include "app_log.h"
#include "app_net.h"

/* APP_IP_ADDR 等を先に展開して IP4_ADDR に5引数として渡すため */
#define NET_IP4_ADDR(p_addr, octets)    IP4_ADDR(p_addr, octets)

#define PHY_REG_ID1                     (2U)
#define PHY_REG_ID2                     (3U)
#define PHY_RESET_RELEASE_WAIT_MS       (100U)

static struct netif  s_netif;
static volatile bool s_rx_pending;
static bool          s_link_up;

/* RMAC 割り込みから呼ばれる。lwIP をメインコンテキストに閉じ込めるため、受信は通知だけして net_poll で処理する */
static void app_ether_cb (ether_callback_args_t * p_args)
{
    if ((ETHER_EVENT_RX_COMPLETE == p_args->event) || (ETHER_EVENT_RX_MESSAGE_LOST == p_args->event))
    {
        s_rx_pending = true;

        return;
    }

    rm_lwip_ether_callback(p_args);
}

void net_core_init (void)
{
    /* sys_timeouts_init() 経由で g_timer0(CMT0 1ms) の Open/Start まで行われる */
    lwip_init();
}

bool net_init (void)
{
    ip4_addr_t ip;
    ip4_addr_t mask;
    ip4_addr_t gw;

    /* PHY(VSC8541)の NRESET# は J44(既定1-2) 経由で P413(ET_RESET) に繋がり、ピン設定の初期値 Low でリセット保持されている。
     * PHY の 25MHz 参照クロック(P304 ETHPHYCLK)は MSTPC28 解除まで出ない（ドライバは Open 内で解除する）ので、
     * 先にクロックを出し、リセット中に安定させてから解除する */
    R_BSP_MODULE_START(FSP_IP_ETHPHY, 0);
    R_BSP_PinAccessEnable();
    R_BSP_PinWrite(ET_RESET, BSP_IO_LEVEL_LOW);
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);
    R_BSP_PinWrite(ET_RESET, BSP_IO_LEVEL_HIGH);
    R_BSP_PinAccessDisable();
    R_BSP_SoftwareDelay(PHY_RESET_RELEASE_WAIT_MS, BSP_DELAY_UNITS_MILLISECONDS);

    NET_IP4_ADDR(&ip, APP_IP_ADDR);
    NET_IP4_ADDR(&mask, APP_NETMASK);
    NET_IP4_ADDR(&gw, APP_GATEWAY);

    /* rm_lwip_ether_init 内で R_RMAC_Open -> R_LAYER3_SWITCH_Open -> PHY Open/ChipInit/自動ネゴ開始まで走る */
    if (NULL == netif_add(&s_netif, &ip, &mask, &gw, &g_lwip_ether0_instance, rm_lwip_ether_init, netif_input))
    {
        /* rm_lwip_ether_init は ERR_IF しか返さないので、もう一度 Open して FSP のエラーコードを得る */
        fsp_err_t err = R_RMAC_Open(&g_ether0_ctrl, &g_ether0_cfg);
        log_printf("netif_add failed: rm_lwip_ether_init -> R_RMAC_Open err=%d\n", (int) err);
        if (FSP_SUCCESS == err)
        {
            (void) R_RMAC_Close(&g_ether0_ctrl);
        }
        else if (FSP_ERR_ETHER_ERROR_PHY_COMMUNICATION == err)
        {
            log_printf("PHY not responding at addr 0\n");
        }

        return false;
    }

    /* 割り込みで lwIP が動く期間を最小にするため netif_add 直後に差し替える */
    fsp_err_t err = R_RMAC_CallbackSet(&g_ether0_ctrl, app_ether_cb, &g_lwip_ether0_instance, NULL);
    if (FSP_SUCCESS != err)
    {
        log_printf("R_RMAC_CallbackSet failed err=%d\n", (int) err);

        return false;
    }

    netif_set_default(&s_netif);
    netif_set_up(&s_netif);

    /* PHY は R_RMAC_Open 成功時点で Open・ChipInit 済み（失敗時は Close されるので読まない） */
    uint32_t  id1  = 0U;
    uint32_t  id2  = 0U;
    fsp_err_t err1 = R_RMAC_PHY_Read(&g_rmac_phy0_ctrl, PHY_REG_ID1, &id1);
    fsp_err_t err2 = R_RMAC_PHY_Read(&g_rmac_phy0_ctrl, PHY_REG_ID2, &id2);
    log_printf("PHY addr 0 id=%04lx:%04lx\n", (unsigned long) id1, (unsigned long) id2);
    if ((FSP_SUCCESS != err1) || (FSP_SUCCESS != err2) || (0xFFFFU == id1) || (0U == id1))
    {
        log_printf("PHY not responding at addr 0\n");
    }

    log_printf("MAC %02x:%02x:%02x:%02x:%02x:%02x\n",
               s_netif.hwaddr[0], s_netif.hwaddr[1], s_netif.hwaddr[2],
               s_netif.hwaddr[3], s_netif.hwaddr[4], s_netif.hwaddr[5]);
    log_printf("IP %s\n", ip4addr_ntoa(netif_ip4_addr(&s_netif)));

    return true;
}

void net_poll (void)
{
    if (s_rx_pending)
    {
        /* 処理中に届いた分を取りこぼさないよう先に下ろす */
        s_rx_pending = false;

        ether_callback_args_t args = {0};
        args.event     = ETHER_EVENT_RX_COMPLETE;
        args.p_context = &g_lwip_ether0_instance;
        rm_lwip_ether_callback(&args);
    }

    /* リンク監視（R_RMAC_LinkProcess）もこの中で 100ms 周期に走る */
    sys_check_timeouts();

    bool up = (0U != netif_is_link_up(&s_netif));
    if (up != s_link_up)
    {
        s_link_up = up;
        log_printf("link %s\n", up ? "up" : "down");
    }
}
