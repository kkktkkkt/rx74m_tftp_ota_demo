#ifndef APP_WDT_H
#define APP_WDT_H

/* IWDT をレジスタスタートモードで動かす（OFS0 は変えない）。32 秒叩かないとリセットする。
 * 一度動かすとリセットまで止められない。確定前の新 FW が固まったら、このリセットで MCUboot が元に戻す */
void wdt_start(void);

/* カウンタを戻す（リフレッシュ）。メインループから呼ぶ */
void wdt_kick(void);

#endif /* APP_WDT_H */
