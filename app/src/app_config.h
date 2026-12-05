/* ユーザごとに変更する設定はこのファイルに集約する */
#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/* IPv4 アドレスはオクテットをカンマ区切りで書く（lwIP の IP4_ADDR に渡すため） */
#define APP_IP_ADDR    192, 168, 11, 100
#define APP_NETMASK    255, 255, 255, 0
#define APP_GATEWAY    192, 168, 11, 1

/* LittleFS 領域。使用範囲 = 0x30000000+OFFSET 〜 +SIZE-1（XSPI0 CS0 先頭基準）。両方 4096 の倍数にすること */
#define APP_FS_OFFSET    (0x00000000U)
#define APP_FS_SIZE      (0x01000000U)

/* XSPI は 1S モードの 3 バイトアドレスで使うため、先頭 16MiB しか指せない（それ以降は先頭に重なり FS を壊す） */
#define APP_FS_ADDR_LIMIT    (0x01000000U)

/* 範囲外を format して他用途の領域を壊さないため、コンパイル時に弾く */
#if ((APP_FS_OFFSET % 4096U) != 0U) || ((APP_FS_SIZE % 4096U) != 0U) || (APP_FS_SIZE == 0U)
 #error "APP_FS_OFFSET/APP_FS_SIZE must be multiples of 4096 and SIZE must not be 0"
#endif
#if ((APP_FS_OFFSET + APP_FS_SIZE) > APP_FS_ADDR_LIMIT)
 #error "APP_FS_OFFSET+APP_FS_SIZE must be <= 16MiB (XSPI 1S mode uses 3-byte addresses)"
#endif

/* TFTP のファイル名の最大長。tftp.c の TFTP_MAX_FILENAME_LEN（配列長）にも使うので整数リテラルで書く */
#define APP_TFTP_NAME_MAX    (64)

/* テスト起動した新 FW を確定するまでの待ち時間。ネットワークと TFTP が動いた状態がこの間続いたら確定する */
#define APP_OTA_CONFIRM_DELAY_MS    (10000U)

/* 更新を受け取ってからリセットするまでの待ち時間。最後の応答（TFTP の ACK）を送り終えるため */
#define APP_OTA_RESET_DELAY_MS      (500U)

/* TFTP でこの名前に put すると、FS ではなく副面に書いて更新する */
#define APP_OTA_TFTP_NAME           "firmware.bin"

/* 試験 O04（起動直後に固まる FW）を作るときだけ 1 にする。WDT のリセットで元の FW に戻ることを確かめる */
#define APP_TEST_HANG_AT_BOOT       (0)

#endif /* APP_CONFIG_H */
