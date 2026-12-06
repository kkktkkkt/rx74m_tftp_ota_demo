#include "hal_data.h"
#include "app_wdt.h"

/* IWDT をレジスタスタートモードで使う（OFS0.IWDTSTRT=1 の既定のまま。OFS は変えない）。
 * IWDTCLK = LOCO 32.768kHz / 2。IWDTCR: RPSS=100%（b13-12=11）、RPES=0%（b9-8=11）でいつでも叩ける。
 * CKS=1/256（b7-4=0101）、TOPS=2048 サイクル（b1-0=11）で 256 × 2048 / 16384Hz = 32 秒（最長）。
 * FS が満杯のとき LittleFS が十数秒戻らないことがある（T12、最長 14.1 秒を観測）ので、WDT（最長約 1.8 秒）ではなくこちらを使う */
#define WDT_IWDTCR     ((3U << 12) | (3U << 8) | (5U << 4) | 3U)

/* IWDTRCR: RSTIRQS=1（アンダフローでリセット） */
#define WDT_IWDTRCR    (0x80U)

void wdt_start (void)
{
    /* カウント開始前に LOCO を動かして安定させる（HW マニュアル §9.5.3） */
    if (0U != R_SYSTEM->LOCOCR)
    {
        R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_CGC);
        R_SYSTEM->LOCOCR = 0U;
        R_BSP_RegisterProtectEnable(BSP_REG_PROTECT_CGC);
        R_BSP_SoftwareDelay(BSP_FEATURE_CGC_LOCO_STABILIZATION_MAX_US, BSP_DELAY_UNITS_MICROSECONDS);
    }

    /* IWDTCR と IWDTRCR はリセット後に 1 回だけ書ける。最初のリフレッシュでカウントが始まる */
    R_IWDT->IWDTCR  = (uint16_t) WDT_IWDTCR;
    R_IWDT->IWDTRCR = (uint8_t) WDT_IWDTRCR;
    wdt_kick();
}

void wdt_kick (void)
{
    R_IWDT->IWDTRR = 0x00U;
    R_IWDT->IWDTRR = 0xFFU;
}
