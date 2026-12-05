# drone_control_board

STM32F303K8T6 用のファームウェアです。CMake 3.22 以上、Ninja、Git、
Arm GNU Toolchain（GCC 11 以上、C++ / newlib を含む）が必要です。
書き込みには STM32CubeProgrammer と ST-LINK を使用します。

## ビルド

リポジトリのルートから実行します。

```sh
cd drone_control_board
# 初回のみ。Drivers が存在する場合は実行不要です。
cmake -P cmake/setup-drivers.cmake
cmake --preset Debug
cmake --build --preset Debug --parallel
```

取得するドライバは `.ioc` と同じ STM32CubeF3 v1.11.6 です。
公式リポジトリのコミットを固定し、HAL / CMSIS のサブモジュールも対応する
コミットを取得します。初回はネット接続が必要です。`Drivers` と `build` は
Git 管理対象外です。既存の `Drivers` は取得スクリプトでは上書きしません。

コンパイラは PATH、Linux の STM32Cube バンドル、`/opt/st` の CubeIDE から
検索します。見つからない場合は `arm-none-eabi-gcc` 等のある `bin` を PATH に
追加してから構成してください。

生成物は `drone_control_board/build/Debug/drone_control_board.{elf,hex,bin}`
です（リポジトリルートからの相対パス）。Release は両方のコマンドの
`Debug` を `Release` に置き換えます。

## 書き込み

基板に電源を供給し、ST-LINK の SWDIO / SWCLK / GND と基板側の対応端子を
接続します。ターゲット電圧検出が必要な ST-LINK では VTref も接続します。
次のコマンドは実機への書き込み、照合、リセットを実行します。

```sh
# 上記と同じ drone_control_board ディレクトリで実行
cmake --build --preset Debug --target flash
```

CubeProgrammer も PATH または Linux の STM32Cube / CubeIDE のインストール先から
検索します。別の場所にある場合は、構成時に指定してください。

```sh
cmake --preset Debug -DSTM32_PROGRAMMER_CLI=/path/to/STM32_Programmer_CLI
```

Linux では ST-LINK の USB アクセス権（ST 提供の udev ルール）が必要です。
実機がない環境では、ビルド成功だけで接続・書き込み成功を確認することはできません。

## VS Code

リポジトリルートを開いて使用します。

- `Ctrl+Shift+B`: Debug ビルド。
- 「タスクの実行」→ `STM32: Flash Debug`: ビルド後、書き込み・照合・リセット。
- `F5`: STM32Cube の ST-LINK 拡張でビルド・書き込み・デバッグを開始し、`main` で停止。

F5 は `STMicroelectronics.stm32cube-ide-debug-stlink-gdbserver` 拡張と、その
バンドルマネージャーで提供される GDB / ST-LINK GDB Server / Programmer を使用します。
使用するデバッグツールのバージョンは、
`drone_control_board/.settings/bundles.store.json` と
`bundles-lock.store.json` に登録しています。別の PC で必要なツールを導入する場合は、
STM32Cube 拡張のターミナルで次を実行してください。

```sh
cd drone_control_board
cube bundle install --project
```

`No bundle project could be found` は、この `.settings` の設定が見つからない場合の
エラーです。`launch.json` の `cwd` が上記ディレクトリを指し、設定ファイルが
存在することを確認してください。設定ファイルを失った場合は、同じディレクトリで
以下を実行して再作成できます。

```sh
cube bundle init --project gnu-gdb-for-stm32@14.3.1+st.2 stlink-gdbserver@7.14.0+st.2 programmer@2.24.0+st.1
```

設定ファイルの役割は [STM32CubeCLI の公式説明](https://dev.st.com/stm32cube-docs/stm32cubecli/latest/en/docs/markup/STM32CubeCLI_Getting_Started/STM32CubeCLI_Project_Workflow.html)を参照してください。

デバッグにはビルド用の `Drivers` とは別に、デバイス定義パック
`STMicroelectronics.stm32f3xx_dfp` が必要です。この環境には 1.2.0 を導入済みです。
別の PC では `STM32Cube: Open Pack Manager` から導入してください。
`Device not found: No matching device: "STM32F303K8Tx"` が表示された場合は、
このパックの導入を確認し、`Developer: Reload Window` で VS Code を再読み込みします。
`launch.json` では `deviceName` を `STM32F303K8T6`、`deviceCore` を `Cortex-M4` に指定します。
ST のこのパックでは `STM32F303K8Tx` ではなく、実際の型番 `STM32F303K8T6` が
デバイス検索名になります。`cube pack list devices` で認識を確認できます。
コマンドラインでのビルド・書き込みは VS Code 拡張なしでも実行できます。

## 確認結果（2026-11-30）

GCC 13.3.1、CMake 3.22.1 で Debug / Release ともにビルド・リンクが成功しました。
ELF / HEX / BIN を生成し、書き込みコマンドの引数を確認しました。

| 構成 | Flash 使用量（64 KiB 中） | RAM 使用量（12 KiB 中） |
| --- | ---: | ---: |
| Debug | 22,664 B | 2,208 B |
| Release | 11,316 B | 2,208 B |

RAM 使用量はリンカで予約したヒープ・スタック領域を含み、実行時の最大使用量を
測定したものではありません。CCMRAM（4 KiB）は未使用です。
CAN ラッパーと ST の EXTI ドライバに未使用引数の警告が残っています。
今回の確認範囲はビルドと書き込み設定までで、実機への書き込み・動作確認は未実施です。
