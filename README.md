# rx74m_fsp_tftp

EK-RX74M で動く TFTP サーバです。PC の TFTP クライアントからファイルを送受信できます。ファイルはボード上の OctaFlash に LittleFS で保存するので、電源を切っても残ります。

## 機能
| 項目 | 内容 |
|---|---|
| プロトコル | TFTP（UDP 69）。lwIP 2.2.0 の tftp サーバ（NO_SYS） |
| モード | `octet`（バイナリ）だけ。`netascii` などは ERROR で断る |
| ブロック長 | 512 B 固定（blksize などのオプションは使わない） |
| 同時接続 | 1 つ（2 つ目は ERROR 2 で断る） |
| ファイル名 | 1〜64 文字。`/` `\` と先頭の `.` は使えない（階層なし） |
| 保存先 | OctaFlash 0x30000000〜0x30FFFFFF（16MiB）、LittleFS 2.9.2 |
| 書き込みの安全性 | 一時ファイルに書き、最後のブロックを受けたら rename で置き換える。転送の中断や電源断があっても、もとのファイルは残る |
| 速度（実測） | PUT 約 100 KiB/s、GET 約 1 MiB/s |

## 必要なもの
- EK-RX74M（Ethernet と USB を PC につなぐ）
- e2 studio と FSP for RX（FSP 1.0.0）、GCC for Renesas RX 14.2
- Renesas Flash Programmer（rfp-cli）。書き込みに使う
- PC 側の試験には Python 3.14（標準ライブラリだけ）

## ビルドと書き込み
1. e2 studio でこのプロジェクトを開き、`configuration.xml` から生成してビルドする。コマンドラインでは次のとおり。

   ```
   e2studio-cli.exe -data <ワークスペース> project build rx74m_fsp/Debug
   ```
2. 書き込む（オンボードの E2 を使う場合）。

   ```
   rfp-cli -d RX74x -t e2l -if fine -a Debug/rx74m_fsp.mot -range FFF00000,FFFFFFFF -run
   ```

オンボードの E2 は、電源投入後に MCU をリセット状態に保ちます。電源を入れ直したあとは、`rfp-cli -d RX74x -t e2l -if fine -sig -run` などで RUN 命令を出すと起動します。

## 設定（`src/app_config.h`）
| マクロ | 既定値 | 意味 |
|---|---|---|
| `APP_IP_ADDR` / `APP_NETMASK` / `APP_GATEWAY` | 192.168.11.100 / 255.255.255.0 / 192.168.11.1 | ボードの IPv4 設定 |
| `APP_FS_OFFSET` / `APP_FS_SIZE` | 0 / 16MiB | FS の範囲（0x30000000 からの相対）。4096 の倍数。合計が 16MiB を超えるとビルドエラー |
| `APP_TFTP_NAME_MAX` | 64 | ファイル名の最大長 |

- FS の範囲は、起動時にマウントできなければこの範囲だけをフォーマットします。範囲外は消しません。
- XSPI は 3 バイトアドレス（1S-1S-1S）で使うので、先頭 16MiB までしか使えません。

## 使い方（Windows の tftp.exe の例）
```
tftp -i 192.168.11.100 PUT local.bin board.bin
tftp -i 192.168.11.100 GET board.bin back.bin
```

## LED と UART ログ
| LED | 意味 |
|---|---|
| 青（LED1）点滅 | 動作中 |
| 緑（LED2）点灯 | 転送中 |
| 赤（LED3）点灯 | エラー（起動失敗、または直前の転送が失敗） |

UART（SCI12、115200bps）に、起動の様子と転送ごとの結果を出します。

```
fs 0x30000000-0x30ffffff block_size=4096 block_count=4096 used=1494 formatted=no
tftp put 'board.bin' 1048576 bytes 9813 ms OK
tftp reject get 'nofile.bin' (lfs err=-2)
```

## 試験
| 種類 | コマンド |
|---|---|
| PC 単体試験（app_tftp.c を RAM 上の LittleFS で試す） | `sh test/pc/run.sh` |
| 実機試験 T01〜T05、T08〜T15 | `python test/tftp_test.py --uartlog <UART ログ> run all` |
| 電源断の試験 T06 / T07（手動） | `python test/tftp_test.py --uartlog <UART ログ> t06 prepare` → `t06 cut`（転送中に電源を切る）→ 再起動 → `t06 verify` → `t07 verify` |

`--uartlog` には、別のプロセスで COM ポートを記録し続けているファイルを渡します（1 行 `HH:MM:SS.fff<TAB>本文<TAB>[hex]`）。指定しない場合、ボード側ログの確認は UNCHECKED になります。

## 注意
- FSP の MX25L プリセットは、XSPI の Address MSB Mask を 0x80 に固定しています。3 バイトアドレスではこの値のせいで 8MiB より後ろが先頭に重なり、FS が壊れます。`src/app_fs.c` の `fs_xspi_unmask()` が、起動時に XSPI の設定を複製してマスクを 0x00 にします。生成物は変更していません。
- `src/third_party/lwip/tftp.c` は lwIP STABLE-2_2_0_RELEASE の tftp.c に 2 か所の修正（`LOCAL PATCH`）を入れたものです。

## ディレクトリ
| パス | 内容 |
|---|---|
| `src/` | アプリ（起動、ネットワーク、FS、TFTP、LED、ログ） |
| `src/third_party/lwip/` | lwIP の tftp.c（修正版） |
| `rx/` `rx_gen/` `rx_cfg/` | FSP が生成するファイル（手で編集しない） |
| `test/` | PC 側の試験（`tftp_test.py`、`pc/`） |
