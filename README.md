# rx74m_tftp_ota_demo

EK-RX74M の TFTP サーバ（lwIP + LittleFS）に、MCUboot（Swap）による OTA 更新を足すデモです。更新の入口は TFTP とブラウザ（HTTP POST）の 2 つにする予定です。

**現在は Phase 5（TFTP とブラウザからの更新、IWDT、異常系の試験）まで済んでいます。** TFTP で `firmware.bin` に put すると、アプリが副面に書いてテスト起動を予約し、ソフトウェアリセットします。MCUboot が署名を確かめて入れ替え（Swap）、新しい FW が 10 秒動いたら確定します。確定する前にリセットされたとき、または新しい FW が固まって IWDT（独立ウォッチドッグタイマ）が切れたときは、元の FW に戻ります。ブラウザから `http://192.168.11.100/` を開いてファイルを送っても、同じ流れで更新します。ここまでを実機で確かめました。計画（`docs/phase0_plan.md`）、試験の記録（`docs/test_report.md`）、試験スクリプト（`test/`）は手元だけに置き、Git には入れていません。本文中の `docs/` と `test/` への参照はその手元のファイルを指します。

| Phase | 内容 | 状態 |
|---|---|---|
| 1 | TFTP サーバの複製、`app/` への移動、改名、ベースラインの確認 | 済み |
| 2 | ブートローダ（`boot/`）、Swap、消去単位の補正（下の節） | 済み |
| 3（前半） | 副面への書き込み（`ota_begin` / `ota_write` / `ota_finish`）、TFTP からの更新、ソフトウェアリセット | 済み |
| 3（後半） | IWDT（固まった新 FW を戻す） | 済み |
| 4 | ブラウザ（HTTP POST）からの更新 | 済み |
| 5 | 異常系の試験 | 済み（電源断はリセットで代用）。LittleFS の lookahead を広げた（下の「注意」） |
| 6 以降 | HTTPS を入れたときのサイズの見積もりなど | 未着手 |

## デモ
PC から TFTP で `firmware.bin` を送り、v2.8.0 から v2.9.0 に更新したときの記録です（実機）。上はボードの HTTP サーバが出す更新ページ、下はボードの UART ログです。TFTP の転送は実際には 0.12 秒で終わるので、GIF ではゆっくり見せています。

![TFTP による FW 更新デモ](media/tftp_ota_demo.gif)

## ディレクトリ
| パス | 内容 |
|---|---|
| `app/` | アプリ。e2 studio プロジェクト `rx74m_tftp_ota_demo` |
| `app/src/` | アプリのソース（起動、ネットワーク、FS、TFTP、LED、ログ、`app_ota.c` = 版の表示、確定、副面への書き込み、リセット。`app_wdt.c` = IWDT。`app_http.c` = 更新ページと POST の受け口） |
| `app/src/fsdata/` | lwIP httpd の見本のファイル（FSP が生成。404 ページなど。更新ページは使わない） |
| `app/src/third_party/lwip/` | lwIP の tftp.c（修正版） |
| `app/rx/` `app/rx_gen/` `app/rx_cfg/` | FSP が生成するファイル（手で編集しない） |
| `media/` | README のデモ GIF |
| `boot/` | ブートローダ `rx74m_tftp_ota_boot`（MCUboot、Swap、ECDSA P-256）。`boot/src/hal_entry.c` と `boot/src/boot_keys.c`（公開鍵）だけが手書き |
| `solution/` | FSP の Solution `rx74m_tftp_ota_solution`。メモリ配置（下の表）、クロック、ピンを boot と app に渡す |
| `script/ota_sign.py` | アプリの ELF を MCUboot のイメージに署名する |
| `test/` | Git 管理外。PC 側の試験（`tftp_test.py`、`pc/`、`uart_cap.ps1`、`ota_mram_dump.py` = MRAM の読み出しから各面のヘッダとトレーラを表示） |
| `docs/` | Git 管理外。`phase0_plan.md`（計画）、`test_report.md`（試験の記録）、`tftp/`（複製元の TFTP サーバの設計・試験の記録） |

## 必要なもの
- EK-RX74M（Ethernet と USB を PC につなぐ）
- e2 studio と FSP for RX（FSP 1.0.0）、GCC for Renesas RX 14.2
- Renesas Flash Programmer（rfp-cli）。書き込みに使う
- PC 側の試験には Python 3.14（標準ライブラリだけ）

## メモリ配置（コード MRAM 1MB、Solution の raPartitions）
| 領域 | アドレス | 大きさ |
|---|---|---|
| ブートローダ（MCUboot） | 0xFFF00000-0xFFF0FFFF | 64KB（使用 約 51KB） |
| 主面（primary、実行する面） | 0xFFF10000-0xFFF7FFFF | 448KB（先頭 0x200 がイメージのヘッダ。アプリは 0xFFF10200 から） |
| 副面（secondary、更新を置く面） | 0xFFF80000-0xFFFEFFFF | 448KB |
| scratch（Swap の作業域） | 0xFFFF0000-0xFFFF7FFF | 32KB |
| 未使用とリセットベクタ | 0xFFFF8000-0xFFFFFFFF | ブートローダのリセットベクタ（0xFFFFFFFC）がある |

## ビルド
- e2 studio のワークスペースは**リポジトリの外**に作る（例: `D:\workspace\rx74m\fsp\ws_ota_demo`）。`.metadata/` をリポジトリに入れないため。
- `solution/`、`boot/`、`app/` の 3 つをインポートし、この順にビルドする（Solution の設定が boot へ、boot の設定が app へ渡る）。
- 生成物（`rx/` `rx_gen/` `rx_cfg/`）はリポジトリに入っているので、そのままビルドできる。`configuration.xml` を変えたときだけ、e2 studio で Generate Project Content を押す。
- コマンドライン（e2 studio の GUI を閉じてから。2026-12-05 に確認）:

  ```
  e2studioc.exe --launcher.suppressErrors -nosplash -application org.eclipse.cdt.managedbuilder.core.headlessbuild -data D:\workspace\rx74m\fsp\ws_ota_demo -build rx74m_tftp_ota_boot/Debug -build rx74m_tftp_ota_demo/Debug
  ```
- アプリのビルドの最後に、FSP の署名スクリプトが「ERROR: The application image version must be defined」を出す。FSP のサンプル鍵で署名しようとして版が無いために止まるもので、ELF と MOT はできている。署名は下の `script/ota_sign.py` で行う。
- 成果物: `boot/Debug/rx74m_tftp_ota_boot.mot`、`app/Debug/rx74m_tftp_ota_demo.elf`

## 署名
- 鍵は ECDSA P-256。秘密鍵はリポジトリの外（`D:\workspace\rx74m\fsp\ota_keys\rx74m_ota_ecdsa_p256.pem`、パスワードなし）に置き、コミットしない（`.gitignore` に `*.pem` `keys/`）。FSP のサンプル鍵は使わない。
- 公開鍵は `boot/src/boot_keys.c` にある。FSP が生成する `boot/rx/mcu-tools/MCUboot/sim/mcuboot-sys/csupport/keys.c`（サンプル鍵）は、`boot/.cproject` でビルドから外している。生成ファイル自体は変えていない。
- 鍵を作り直すとき: `python boot/rx/mcu-tools/MCUboot/scripts/imgtool.py keygen -k <鍵>.pem -t ecdsa-p256` → `getpub -k <鍵>.pem -l c` の出力で `boot_keys.c` の配列を置き換え、ブートローダを書き直す。

| 用途 | コマンド |
|---|---|
| 主面に書く初回の FW（確定済み） | `python script/ota_sign.py app/Debug/rx74m_tftp_ota_demo.elf --version 1.0.0 --confirm -o test/out/ota/app_v1_confirm.bin` |
| デバッガで副面に置く更新（テスト起動の要求つき） | `python script/ota_sign.py app/Debug/rx74m_tftp_ota_demo.elf --version 2.0.0 --pad -o test/out/ota/app_v2_pad.bin` |
| TFTP で送る更新 | `python script/ota_sign.py app/Debug/rx74m_tftp_ota_demo.elf --version 1.2.0 -o test/out/ota/app_v120.bin`（`--confirm` も `--pad` も付けない。`--pad` を付けると面の大きさまで埋まり、受け付けない） |

- スクリプトは ELF が 0xFFF10200 から始まり面に収まることを確かめ、`imgtool sign`（`--align 32 --max-align 32 --header-size 0x200 --pad-header --slot-size 0x70000 --max-sectors 14`）のあと `imgtool verify` で署名を確かめる。
- 鍵の場所は `--key` か環境変数 `OTA_SIGN_KEY` で変えられる。

## 書き込み（オンボードの E2 を使う）
`R` は `rfp-cli -d RX74x -t e2l -if fine -noquery` とする。

| 目的 | コマンド |
|---|---|
| ブートローダと初回の FW を書いて起動 | `R -p -v -range FFF00000,FFFFFFFF -file boot/Debug/rx74m_tftp_ota_boot.mot -bin FFF10000 test/out/ota/app_v1_confirm.bin -run` |
| 副面に更新を置いて再起動（Swap が起きる） | `R -p -v -range FFF80000,FFFEFFFF -bin FFF80000 test/out/ota/app_v2_pad.bin -run` |
| 副面を空にする | `R -p -v -range FFF80000,FFFEFFFF -bin FFF80000 <0xFF だけの 448KB のファイル>` |
| コード MRAM を全部読む | `R -rb FFF00000 1048576 dump.bin` → `python test/ota_mram_dump.py dump.bin` |
| 起動だけ（リセットして走らせる） | `R -sig -run` |

| 状況 | 操作 |
|---|---|
| SW6-Pin1=OFF（Debug on-board） | オンボード E2 が電源投入後に MCU をリセット状態に保つ。`rfp-cli -d RX74x -t e2l -if fine -sig -run` で起動させる |

- `-range` をコード MRAM（`FFF00000,FFFFFFFF`）の外へ広げない。`boot.mot` には OFS のレコードも入っているが、`-range` の外なので書かれない（rfp-cli の表示で、書いた範囲がコード MRAM だけであることを確認済み）。
- rfp-cli は MRAM を消去しない。書いた範囲だけが変わる。
- OFS（GUI の設定）と、rfp-cli の `-fo` / `-dlm` / `-erase-chip` は使わない。戻せない操作が含まれる（[docs/phase0_plan.md](docs/phase0_plan.md) §12）。

## 更新の流れ
送り方: `python test/ota_put.py test/out/ota/app_v120.bin`（実機で確認）。どの TFTP クライアントでも、`firmware.bin` という名前で octet の put をすればよい（例: `tftp -i 192.168.11.100 PUT app_v120.bin firmware.bin`。Windows の tftp.exe では未確認）

1. アプリが `firmware.bin` への put を受けると、副面のトレーラを消してから、受け取ったデータを 32B ずつ副面に書く。
2. 最後のブロックで、ヘッダ（magic）と TLV までそろっているかを確かめ、`boot_set_pending(0)` でテスト起動を予約する。そのあと最後の ACK を返し、`APP_OTA_RESET_DELAY_MS`（500ms）後にソフトウェアリセット（SWRR）する。
3. MCUboot が副面のトレーラに「テスト起動の要求」（magic）を見つけると、副面のイメージの署名を確かめてから、scratch を使って主面と入れ替える（Swap）。
4. 新しい FW はテスト起動の状態で動く。UART に `fw version` と `ota: primary ... -> test boot, confirm pending` を出す。
5. ネットワークと TFTP サーバが動いた状態が `APP_OTA_CONFIRM_DELAY_MS`（10 秒）続いたら、`boot_set_confirmed()` で確定する（`ota: confirm OK`）。
6. 確定する前にリセットされると、MCUboot が元の FW に戻す（revert）。戻したあとの副面はトレーラが消えているので、再び入れ替わることはない。

| 受け付けないもの | 結果（実機で確認） |
|---|---|
| テスト起動中（確定前）の更新 | `ota: confirm pending` で断る。副面に戻し先の旧 FW があるため |
| イメージでないデータ、途中で切れたイメージ | 最後のブロックで ERROR を返す（`no image header` / `image truncated`）。リセットしない |
| 面に入らない大きさ（`--pad` 付きなど） | 超えた時点で ERROR を返す（`image too large`） |
| 転送の途中で止まったもの | タイムアウトで中止（`ota: aborted`）。トレーラは消えているので MCUboot は副面を使わない |
| 署名が合わないもの（別の鍵、改ざん） | アプリは受け付けてリセットするが、MCUboot が署名の確認で断り、元の FW のまま起動する |
| `firmware.bin` の get | `write only` で断る |

### ブラウザからの更新（HTTP）
| 項目 | 内容 |
|---|---|
| ページ | `http://192.168.11.100/`。FW に内蔵（`app/src/app_http.c`）。現在の版（`/version.txt`、2 秒ごと）、ファイル選択、送信ボタン、進み具合のバー、結果を出す |
| 送り方 | ページの JavaScript が `POST /update` に、ファイルをそのまま本文にして送る（`Content-Type: application/octet-stream`、multipart は使わない） |
| コマンドで送る | `curl -H "Content-Type: application/octet-stream" --data-binary @test/out/ota/app_v280.bin http://192.168.11.100/update` |
| 応答 | 本文 `OK <バイト数> bytes, rebooting to test the new FW` または `NG <理由>`（理由は TFTP と同じ。ほかに `no Content-Length`、`incomplete body`） |
| そのあと | TFTP と同じ（テスト起動の予約、500ms 後にリセット、10 秒で確定） |
| FSP の設定 | lwIP の `LwIP TCP` を Enabled。LwIP HTTP Server を追加し、Support POST、Custom Files、Dynamic Headers を Enabled。HTTPS は Disabled、ポート 80 |
| 同時 | 更新は 1 つずつ。TFTP の更新中や確定前は断る（副面を共有するため）。POST の途中で接続が切れたら、書きかけは捨てる（`ota: aborted`） |

### 固まった新 FW を戻す（IWDT）
| 項目 | 内容 |
|---|---|
| 使うもの | IWDT（独立ウォッチドッグタイマ）のレジスタスタートモード。OFS0 は既定（IWDTSTRT=1）のままで、変えない |
| 時間 | IWDTCLK（LOCO 32.768kHz の 1/2）の 1/256 × 2048 サイクル = 32 秒。WDT（PCLKB 系）では最長約 1.8 秒しか取れず、FS が満杯のときの LittleFS の停止（最長 14.1 秒を観測）でリセットされるため、IWDT にした |
| 動かす場所 | `hal_entry()` の最初（`wdt_start()`）。メインループで毎回叩く（`wdt_kick()`）。一度動かすとリセットまで止められない |
| 戻る仕組み | 確定前の FW が 32 秒叩かないと IWDT がリセットする。MCUboot は確定していない主面を見て元の FW に戻す |
| 実機の結果 | 起動直後に固まる FW（`APP_TEST_HANG_AT_BOOT` を 1 にしてビルド）を TFTP で送ると、約 31.4 秒後にリセットされ（RSTSR1 の IWDTRF=1）、元の FW（確定済み）で起動した |
| 守れない範囲 | `hal_entry()` より前（スタートアップ、BSP の初期化）で固まった場合は IWDT が動いていないので戻らない。そこまで守るには、ブートローダで IWDT を動かす（アプリは必ず叩く前提になる）か、OFS0 のオートスタートモードにする（OFS の変更が要る）|

## 試験
| 種類 | コマンド |
|---|---|
| PC 単体試験（app_tftp.c を RAM 上の LittleFS で試す） | `sh test/pc/run.sh` |
| UART の記録（別のウィンドウで流し続ける） | `powershell -ExecutionPolicy Bypass -File test/uart_cap.ps1 -Out test/out/uart.log -Seconds 1800 -Port COM8` |
| 実機試験 T01〜T05、T08〜T15 | `python test/tftp_test.py --uartlog test/out/uart.log run all` |
| TFTP で更新を送る | `python test/ota_put.py test/out/ota/app_v120.bin` |
| HTTP で更新を送る | 上の「ブラウザからの更新」の curl、またはブラウザ |
| 受け付けてはいけない更新の試験（リセットしないもの 5 件） | `python test/ota_neg.py test/out/ota/app_v130.bin test/out/ota/app_v110_confirm.bin` |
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
| ファイル名 | 1〜64 文字。`/` `\` と先頭の `.` は使えない（階層なし）。`firmware.bin` は更新用（FS には書かない） |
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
| `APP_OTA_CONFIRM_DELAY_MS` | 10000 | テスト起動した新 FW を確定するまでの待ち時間（ネットワークと TFTP が動いている間に数える） |
| `APP_OTA_RESET_DELAY_MS` | 500 | 更新を受け取ってからリセットするまでの待ち時間（最後の ACK を送るため） |
| `APP_OTA_TFTP_NAME` | `"firmware.bin"` | この名前への put は FS ではなく副面に書く |
| `APP_TEST_HANG_AT_BOOT` | 0 | 試験用。1 にすると起動直後に IWDT を叩かずに止まる FW になる（固まった FW から戻ることの確認用） |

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
- **LittleFS の lookahead**: FSP が生成する設定は `lookahead_size`=16B（128 ブロック分）で、FS（4096 ブロック）が満杯に近いと空きを探すたびに全体を何度も読み、メインループが最長 13.5 秒止まった（試験 T12 がタイムアウト）。`app/src/app_fs.c` で 512B（全ブロック分）に広げ、止まらなくなった（実機で確認）。FS の中身の形式は変わらない。RAM は 512B 増える。
- `app/src/third_party/lwip/tftp.c` は lwIP STABLE-2_2_0_RELEASE の tftp.c に 2 か所の修正（`LOCAL PATCH`）を入れたもの。

## FSP の MCUboot Port（rm_mcuboot_port）の消去単位への対応
**状態: Phase 2 で実装し、実機で効果を確かめた（2026-12-05）。** 実装は `boot/src/hal_entry.c` と `app/src/app_ota.c` の `__wrap_flash_area_erase()`。詳細は [docs/phase0_plan.md](docs/phase0_plan.md) §5、§16、§16.1。

### 問題
| 項目 | 内容 |
|---|---|
| 呼ぶ側 | RX FSP v1.0.0 の rm_mcuboot_port の `flash_map.c` の `flash_area_erase()` は、消去長を 32KB（`RM_MCUBOOT_PORT_INTERNAL_FLASH_BLOCK_SIZE`=0x8000）で割った個数を `R_MRAM_Erase()` に渡す |
| 呼ばれる側 | r_mram（Flash on MRAM）は 1 ブロックを書き込み単位の 32B と定めている（FSP の MRAM 文書） |
| 結果 | 32KB の消去で 32B しか消えない。32KB 未満の消去では何も消えない |
| ハード | MRAM に消去の操作は無い。`R_MRAM_Erase` は 0xFF を書いて消去を模している（HW マニュアル R01UH1055JJ0110 §67.13.3） |

### 影響（実機で確認）
- Overwrite Only（FSP の既定）では表に出にくい（ソースからの推測）。古いイメージは 32KB ごとに先頭 32B が消え、ヘッダの magic が消えて無効になるため。
- Swap では、修正を外したブートローダで次のことが起きた（[docs/test_report.md](docs/test_report.md) の A'）。
  - 副面のトレーラの magic が消えずに残り、リセットのたびに v1 と v2 が入れ替わった。
  - 主面の image_ok が前のイメージの値のまま残り、テスト起動の FW が確定済みに見えた（戻しの保護が効かない）。
- 修正を入れたブートローダでは、Swap のあと副面のトレーラが 0xFF に消え、入れ替わりは 1 回で止まった。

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
    if (((uint64_t) off + len) > area->fa_size) { return -1; }
    FSP_CRITICAL_SECTION_DEFINE;
    FSP_CRITICAL_SECTION_ENTER;
    fsp_err_t err = R_MRAM_Erase(gp_mcuboot_flash_ctrl, area->fa_off + off, len / BSP_FEATURE_MRAM_PROGRAMMING_SIZE_BYTES);
    FSP_CRITICAL_SECTION_EXIT;
    return (FSP_SUCCESS == err) ? 0 : -1;
}
```

### 設定場所
- リンカの User defined options（`.cproject` の `linker.other.userDefinedOptions`）に `-Wl,--wrap=flash_area_erase` を足した。ブートローダとアプリの Debug と Release の 4 か所。e2 studio の画面では Project Properties → C/C++ Build → Settings → Linker → Other。
- 効いているかは、ELF に `___wrap_flash_area_erase` があり、元の `_flash_area_erase` が無いこと（`rx-elf-nm`）で分かる。

### 確認方法
- Swap の前後でコード MRAM を `rfp-cli ... -rb FFF00000 1048576 dump.bin` で読み、`python test/ota_mram_dump.py dump.bin` で各面のトレーラを見る。

### 外す条件
- RX FSP の `flash_map.c` が直ったら（MRAM の分岐の `sector_size` が書き込み単位になったら）、`--wrap` と自前の関数を外す。
