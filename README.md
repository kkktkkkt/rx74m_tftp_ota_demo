# rx74m_tftp_ota_demo

EK-RX74M の TFTP サーバ（lwIP + LittleFS）に、MCUboot（Swap）による OTA 更新を足すデモです。更新の入口は TFTP とブラウザ（HTTP POST）の 2 つにする予定です。

**現在は Phase 1（複製とベースライン）です。OTA はまだ入っていません。** 動くのは複製元と同じ TFTP サーバだけです。計画は [docs/phase0_plan.md](docs/phase0_plan.md) にあります。

| Phase | 内容 | 状態 |
|---|---|---|
| 1 | TFTP サーバの複製、`app/` への移動、改名、ベースラインの確認 | 作業中 |
| 2 | ブートローダ（`boot/`）、Swap、消去単位の補正（下の節） | 未着手 |
| 3 以降 | TFTP / HTTP での更新、確認と戻し | 未着手 |

## ディレクトリ
| パス | 内容 |
|---|---|
| `app/` | アプリ。e2 studio プロジェクト `rx74m_tftp_ota_demo` |
| `app/src/` | アプリのソース（起動、ネットワーク、FS、TFTP、LED、ログ） |
| `app/src/third_party/lwip/` | lwIP の tftp.c（修正版） |
| `app/rx/` `app/rx_gen/` `app/rx_cfg/` | FSP が生成するファイル（手で編集しない） |
| `boot/` | ブートローダ `rx74m_tftp_ota_boot`（Phase 2 で作る。まだ無い） |
| `test/` | PC 側の試験（`tftp_test.py`、`pc/`、`uart_cap.ps1`） |
| `docs/` | `phase0_plan.md`（計画）、`tftp/`（複製元の TFTP サーバの設計・試験の記録） |

## 必要なもの
- EK-RX74M（Ethernet と USB を PC につなぐ）
- e2 studio と FSP for RX（FSP 1.0.0）、GCC for Renesas RX 14.2
- Renesas Flash Programmer（rfp-cli）。書き込みに使う
- PC 側の試験には Python 3.14（標準ライブラリだけ）

## ビルド
- e2 studio のワークスペースは**リポジトリの外**に作る（例: `D:\workspace\rx74m\fsp\ws_ota_demo`）。`.metadata/` をリポジトリに入れないため。
- 生成物（`app/rx/` `app/rx_gen/` `app/rx_cfg/`）はリポジトリに入っているので、そのままビルドできる。`configuration.xml` を変えたときだけ、e2 studio で Generate Project Content を押す（e2studio-cli に生成のコマンドは無い）。
- インポートのとき、e2 studio が生成物を LF で書き直すので、`git status` に `M` と出ることがある。中身は同じ（2026-12-05 に 465 ファイルすべてがインデックスとバイト単位で一致することを確認）。
- コマンドライン（2026-12-05 に実行して確認。ビルドは約 36 秒）:

  ```
  e2studio-cli.exe -data D:\workspace\rx74m\fsp\ws_ota_demo project import D:\workspace\rx74m\fsp\rx74m_tftp_ota_demo\app
  e2studio-cli.exe -data D:\workspace\rx74m\fsp\ws_ota_demo project build rx74m_tftp_ota_demo/Debug
  ```
- 成果物: `app/Debug/rx74m_tftp_ota_demo.mot`

## 書き込み（オンボードの E2 を使う）
```
rfp-cli -d RX74x -t e2l -if fine -a app/Debug/rx74m_tftp_ota_demo.mot -range FFF00000,FFFFFFFF -run
```

| 状況 | 操作 |
|---|---|
| SW6-Pin1=OFF（Debug on-board） | オンボード E2 が電源投入後に MCU をリセット状態に保つ。`rfp-cli -d RX74x -t e2l -if fine -sig -run` で起動させる |

- `-range` をコード MRAM（`FFF00000,FFFFFFFF`）の外へ広げない。
- OFS（GUI の設定）と、rfp-cli の `-fo` / `-dlm` / `-erase-chip` は使わない。戻せない操作が含まれる（[docs/phase0_plan.md](docs/phase0_plan.md) §12）。

## 試験
| 種類 | コマンド |
|---|---|
| PC 単体試験（app_tftp.c を RAM 上の LittleFS で試す） | `sh test/pc/run.sh` |
| UART の記録（別のウィンドウで流し続ける） | `powershell -ExecutionPolicy Bypass -File test/uart_cap.ps1 -Out test/out/uart.log -Seconds 1800 -Port COM8` |
| 実機試験 T01〜T05、T08〜T15 | `python test/tftp_test.py --uartlog test/out/uart.log run all` |
| 電源断の試験 T06 / T07（手動） | `python test/tftp_test.py --uartlog <UART ログ> t06 prepare` → `t06 cut`（転送中に電源を切る）→ 再起動 → `t06 verify` → `t07 verify` |

- `--uartlog` のファイルは 1 行 `HH:MM:SS.fff<TAB>本文<TAB>[hex]`。指定しない場合、ボード側ログの確認は UNCHECKED になる。
- `test/out/` は先に作っておく（`uart_cap.ps1` はフォルダを作らない）。

## TFTP サーバの仕様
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

使い方（Windows の tftp.exe の例）:
```
tftp -i 192.168.11.100 PUT local.bin board.bin
tftp -i 192.168.11.100 GET board.bin back.bin
```

### 設定（`app/src/app_config.h`）
| マクロ | 既定値 | 意味 |
|---|---|---|
| `APP_IP_ADDR` / `APP_NETMASK` / `APP_GATEWAY` | 192.168.11.100 / 255.255.255.0 / 192.168.11.1 | ボードの IPv4 設定 |
| `APP_FS_OFFSET` / `APP_FS_SIZE` | 0 / 16MiB | FS の範囲（0x30000000 からの相対）。4096 の倍数。合計が 16MiB を超えるとビルドエラー |
| `APP_TFTP_NAME_MAX` | 64 | ファイル名の最大長 |

- FS の範囲は、起動時にマウントできなければこの範囲だけをフォーマットする。範囲外は消さない。
- XSPI は 3 バイトアドレス（1S-1S-1S）で使うので、先頭 16MiB までしか使えない。

### LED と UART ログ
| LED | 意味 |
|---|---|
| 青（LED1）点滅 | 動作中 |
| 緑（LED2）点灯 | 転送中 |
| 赤（LED3）点灯 | エラー（起動失敗、または直前の転送が失敗） |

UART（SCI12、115200bps）に、起動の様子と転送ごとの結果を出す。

```
fs 0x30000000-0x30ffffff block_size=4096 block_count=4096 used=1494 formatted=no
tftp put 'board.bin' 1048576 bytes 9813 ms OK
tftp reject get 'nofile.bin' (lfs err=-2)
```

### 注意
- **Address MSB Mask**: FSP の MX25L プリセットは、XSPI の Address MSB Mask を 0x80 に固定している。3 バイトアドレスではこの値のせいで 8MiB より後ろが先頭に重なり、FS が壊れる。`app/src/app_fs.c` の `fs_xspi_unmask()` が、起動時に XSPI の設定を複製してマスクを 0x00 にする。生成物は変更していない。
- `app/src/third_party/lwip/tftp.c` は lwIP STABLE-2_2_0_RELEASE の tftp.c に 2 か所の修正（`LOCAL PATCH`）を入れたもの。

## FSP の MCUboot Port（rm_mcuboot_port）の消去単位への対応
**状態: Phase 2 で実装予定（まだコードは無い）。** 詳細は [docs/phase0_plan.md](docs/phase0_plan.md) §5、§16、§16.1。

### 問題
| 項目 | 内容 |
|---|---|
| 呼ぶ側 | RX FSP v1.0.0 の rm_mcuboot_port の `flash_map.c` の `flash_area_erase()` は、消去長を 32KB（`RM_MCUBOOT_PORT_INTERNAL_FLASH_BLOCK_SIZE`=0x8000）で割った個数を `R_MRAM_Erase()` に渡す |
| 呼ばれる側 | r_mram（Flash on MRAM）は 1 ブロックを書き込み単位の 32B と定めている（FSP の MRAM 文書） |
| 結果 | 32KB の消去で 32B しか消えない。32KB 未満の消去では何も消えない |
| ハード | MRAM に消去の操作は無い。`R_MRAM_Erase` は 0xFF を書いて消去を模している（HW マニュアル R01UH1055JJ0110 §67.13.3） |

### 影響（ソースからの推測。実機での確認は Phase 2）
- Overwrite Only（FSP の既定）では表に出にくい。古いイメージは 32KB ごとに先頭 32B が消え、ヘッダの magic が消えて無効になるため。
- Swap では次の問題が起きる見込み。
  - 副面のトレーラの magic が消えずに残り、起動のたびに入れ替わる。
  - 主面の image_ok / copy_done が残り、新 FW が確認済みに見えて元に戻らない。または途中の電源断から再開できない。

### 経緯
| FSP | `flash_map.c` の消去 |
|---|---|
| RA FSP v6.0.0〜v6.2.0 | 同じコード（32KB 単位で数える） |
| RA FSP v6.3.0 | `sector_size = BSP_FEATURE_MRAM_PROGRAMMING_SIZE_BYTES` の 1 行が直された（呼ぶ側の修正。r_mram は同じ） |
| RX FSP v1.0.0（GitHub renesas/rx-fsp の最新も） | 直す前のまま |

### 対応方法
- 生成物（`rx/`）は編集しない。
- ブートローダとアプリのリンカオプションに `-Wl,--wrap=flash_area_erase` を足し、RA v6.3.0 と同じ計算をする `__wrap_flash_area_erase()` を自前のソースに置く。
  - `len / BSP_FEATURE_MRAM_PROGRAMMING_SIZE_BYTES` 個を `R_MRAM_Erase` に渡す。
  - 面の範囲を超える要求は拒否する。
  - 割り込み禁止の中で呼ぶ。
- `flash_area_erase` を呼ぶのは bootutil（別のオブジェクト）だけなので、`--wrap` で全部の呼び出しが差し替わる。
- `R_MRAM_Erase` の意味（32B 単位）は変えない。

```c
/* RX FSP 1.0.0 flash_map.c passes len/32KB to R_MRAM_Erase, which counts 32B units (fixed in RA FSP v6.3.0) */
int __wrap_flash_area_erase(const struct flash_area * area, uint32_t off, uint32_t len)
{
    if ((off + len) > area->fa_size) { return -1; }
    FSP_CRITICAL_SECTION_DEFINE;
    FSP_CRITICAL_SECTION_ENTER;
    fsp_err_t err = R_MRAM_Erase(gp_mcuboot_flash_ctrl, area->fa_off + off, len / BSP_FEATURE_MRAM_PROGRAMMING_SIZE_BYTES);
    FSP_CRITICAL_SECTION_EXIT;
    return (FSP_SUCCESS == err) ? 0 : -1;
}
```

### e2 studio での設定場所
- Project Properties → C/C++ Build → Settings → Linker → Other の追加オプションに `-Wl,--wrap=flash_area_erase` を足す（正確な画面名は Phase 2 で確定する）。ブートローダとアプリの両方に入れる。設定は `.cproject` に保存される。

### 確認方法（Phase 2）
- Swap の前後で、scratch と各面のトレーラを `rfp-cli -d RX74x -t e2l -if fine -rb <addr> <size> <file>` で読み、0xFF に消えていることを見る。

### 外す条件
- RX FSP の `flash_map.c` が直ったら（MRAM の分岐の `sector_size` が書き込み単位になったら）、`--wrap` と自前の関数を外す。
