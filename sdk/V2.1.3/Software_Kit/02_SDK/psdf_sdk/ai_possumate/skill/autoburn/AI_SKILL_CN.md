---
name: autoburn
description: "ai_possumate 中文 Agent 使用规则：环境发现、prepare/build、进入烧录模式、烧录/复位、串口监控、HIF、解析与安装流程。"
lang: zh-CN
---

# ai_possumate Agent 使用规则（中文）

> 语言：中文
> 语种标记：`lang: zh-CN`

## 目标

`psmate` 是公开命令名，`autoburn` 是 Skill 包名。本规则要求 Agent 不要硬编码 SDK 路径、工程路径、COM 口或波特率，而是在修改工程或操作硬件之前先发现并确认。

最简单流程由 `README_CN.md` 开头定义：把 `ai_possumate` 放入 SDK 的工程目录，由 Agent 读取中文 README 和本规则，在用户确认参数后自动完成编译、烧录、复位和监控。

## 执行前必须确认参数

开始 `prepare`、`build`、`burn` 或 `workflow` 前，需要和用户二次确认：

- 工程文件夹路径：例如 `D:\psic_sdk3\project\hello_word`。
- CDK 工程目录：`project.cdkproj` 所在文件夹，例如 `...\cdk`、`...\cdk_6130_1812_cpus`、`...\cdk_6240_cpuf`。
- 烧录/控制台/Shell 监控使用的本机可识别 `COMx` 端口，以及实际使用的控制台串口。
- HIF 进 upgrade/采集/转存前，检查工程 `CONFIG_HIF_PHY_TYPE`（`1`=UART，`2`=I2C，`4`=SPI）；HIF SPI 默认使用本地 CH347 SPI，HIF 采集/HIF 转存同样不使用 `COMx`。
- 波特率：烧录默认 `921600`，Shell/LOG 监控默认 `115200`，HIF 以工程 PHY 配置为准。
- 首次下载是否需要用户手动进入烧录模式。
- 是否在烧录后自动复位并启动固件。
- 是否执行监控，以及监控端口、时长、`--hex` 和输出文件。

用户不知道具体值时，先执行 `psmate discover`、`doctor` 和 `ports`，报告真实结果后再向用户确认。缺少或存在歧义的参数只列出缺失项，不要猜测。

## 自动演示顺序

README 批准的自动流程按以下顺序执行：

1. 读取 `README_CN.md` 和本 `AI_SKILL_CN.md`。
2. 发现并确认 SDK 根目录、工程文件夹路径、CDK 工程目录和 COM 口。
3. 执行 `prepare`/`build`，确认 `BUILD_OK=1`。
4. 当前固件支持自动进入烧录模式时，使用 `upgrade --mode shell`、`upgrade --mode hif` 或 `workflow --enter-mode shell/hif`。
5. 第一次下载固件时，如果无法自动进入或自动进入失败，停下来请用户手动进入烧录模式，然后继续。
6. 烧录并复位/启动固件。
7. 监控控制台或 LOG 串口，确认固件正常运行。

README 开头的自动演示请求视为已预先批准；除非缺少必要参数或要打开监控串口，不要对每个步骤重复询问。

## 环境发现

```powershell
psmate discover --json
psmate doctor
psmate ports
```

检查项：

- `SDK_ROOT` 必须同时包含 `project/` 和 `platform/`。
- `CDK_MAKE` 必须指向 `cdk-make.exe`，不能使用 MINGW 的 `make`、`mingw32-make` 或 `gcc`。
- `DOWNLOAD_DLL` 必须指向存在的 `DownloadLib.dll`。
- `PROJECT_PATHS` 必须包含用户要编译的工程文件夹。
- `PORTS` 必须包含用户确认的 COM 口。

`discover --json` 会输出 `project_paths`，优先使用完整工程路径。

## 烧录文件复制策略

默认关闭文件复制。`psmate burn` 默认直接使用 SDK 内的
`DownloadLib.dll` 和固件原始路径烧录；正常烧录时不要复制文件，也不要替用户
选择复制路径。

只有用户明确允许复制，并确认本地复制路径后，才可以使用 `--copy-dir` 执行：

```powershell
psmate burn --project %PROJECT_PATH% --config %CDK_DIR% --port %COMPORT% --baud 921600 --copy-dir D:\path\to\local\staging
```

如果检测到 `DownloadLib.dll` 或固件镜像位于 UNC/网络路径，或用户电脑出现
DownloadLib 无法从网络位置加载的报错，必须在烧录前停止，先询问用户是否允许
复制以及复制到哪个本地路径，再使用 `--copy-dir` 烧录。不得自动复制，也不得
自行指定复制路径。

## 常用命令

```powershell
psmate prepare --project %PROJECT_PATH% --config %CDK_DIR%
psmate build --project %PROJECT_PATH% --config %CDK_DIR%
psmate workflow --project %PROJECT_PATH% --config %CDK_DIR% --port %COMPORT% --baud 921600
psmate burn --project %PROJECT_PATH% --config %CDK_DIR% --port %COMPORT% --baud 921600
psmate monitor --port %COMPORT% --baud 115200 --duration 10
psmate reset --port %COMPORT% --baud 921600
psmate clean-cdk-cache --project-root %SDK_ROOT%\project --dry-run
```

参数说明：

- `--project`：工程目录名或工程文件夹绝对路径。
- `--config`：`project.cdkproj` 所在目录，或 CDK 编译配置名。
- `--port`：DownloadLib 烧录串口。
- `--console-port`：与烧录串口不同时的控制台串口。
- `--baud`：DownloadLib 波特率，默认 `921600`。
- `--shell-baud`：Shell/HIF 自动进入烧录模式使用的串口波特率。
- `--enter-mode shell`：通过 shell `upgrade` 自动进入烧录模式。
- `--enter-mode hif`：通过 HIF 唤醒和 reboot 自动进入烧录模式。
- `--dry-run`：只校验流程，不修改工程文件，也不打开串口。
- `reset`：使用内置 `tools\reset.ps1` / `reset.cmd` 调用 DownloadLib `ReBoot` 复位，端口通过 `--port` 配置。
- `clean-cdk-cache`：清理 CDK 工程缓存，默认扫描 `%SDK_ROOT%\project`，只保留 `after_build.sh` 与 `*.cdkproj`。

工程下只有一个 CDK 目录时，`--config` 可以省略；有多个 CDK 目录时，先按用户描述的板级匹配目录名，无法唯一匹配时再请用户确认 `--config`。

## COM 与 SPI 通道职责

所有流程先明确通道归属；换机器、换开发板或换工具目录都不能改变这条规则：

1. 选择 HIF 进烧录前，先检查工程宏 `CONFIG_HIF_PHY_TYPE`：
   - `1` = HIF UART，使用 `COMx`。
   - `2` = HIF I2C，按实际 I2C 设备/接口处理。
   - `4` = HIF SPI，默认使用本地 CH347 的 SPI 设备。
2. 工程宏为 `4` 时，HIF 进烧录默认走 CH347 SPI，不通过 `COMx`。如果 SPI 不可用或失败，先回读工程实际宏并确认，再决定是否切换其它 HIF PHY。
3. 进入 upgrade 烧录模式后，烧录固件、`reset` 复位、串口监控统一切回开发板对应的 `COMx`。
4. 如果使用 Shell 进烧录模式，则进烧录、烧录、复位、监控全程使用同一个 `COMx`，不得混用 SPI。
5. HIF 采集和 HIF 转存只使用 CH347 SPI；UART 烧录/Shell 流程只使用 `COMx`。
   SPI 工具入口：`python hif_tools\hif_spi_enter_upgrade.py`（唤醒 + 进烧录），可用性检查用 `python hif_tools\hif_spi_collect.py --check`。

## 内置复位与缓存清理

`ai_possumate\tools\reset.ps1` / `reset.cmd` 是 ai_possumate 内置复位脚本；SDK 根目录的 `reset_com109.*` 保留给手动使用，不改动。`psmate reset` 和 `burn --auto-reset` 都调用该脚本。脚本与根目录脚本同款，使用 `DownloadLib.Download.ConnectDevice` 和 `DownloadLib.DownloadApi.ReBoot` 完成复位；成功后输出 `RESET_CODE=89`（`0x59`）和 `RESET_OK=1`。不再使用写 SRAM `0x20` 或 BROM `0x13` 指令。

`ai_possumate\tools\clean_cdk_cache.ps1` / `clean_cdk_cache.cmd` 是独立的 CDK 缓存清理脚本；`psmate clean-cdk-cache` 将其封装为模块命令。默认扫描 `%SDK_ROOT%\project` 下包含 `*.cdkproj` 的 `cdk`/`cdk_*` 目录，只保留 `after_build.sh` 与 `*.cdkproj`。真实清理前必须先使用 `--dry-run` 预览，且 `--project-root` 必须由用户确认。

## 手动步骤

环境发现通过后：

```powershell
psmate prepare --project %PROJECT_PATH% --config %CDK_DIR%
psmate build --project %PROJECT_PATH% --config %CDK_DIR%
psmate burn --project %PROJECT_PATH% --config %CDK_DIR% --port %COMPORT% --baud 921600
```

烧录默认开启回读校验。只有用户明确选择关闭时才传 `--no-read-back-check`；开启且成功时输出
`READ_BACK_CHECK=enabled` 和 `READ_BACK_CHECK_OK=1`，比对失败会作为 DownloadLib 回读错误返回，不能当作烧录成功。

首次烧录建议先加入 `--dry-run`。烧录完成后如果出现 `AUTO_RESET_OK=1`，说明固件已复位/启动；需要确认运行状态时再执行监控：

```powershell
psmate monitor --port %COMPORT% --baud 115200 --duration 10
```

监控前必须再次确认串口、波特率、时长和输出参数。不要在用户未确认时自动打开串口。

## 宏规则

`CONFIG_SHELL` 与 `CONFIG_SYS_SHELL` 必须绑定开启：`prepare` 会一起补齐或保持，绝不会只开启其中一个。

- 启用 `CONFIG_SYS_SHELL` 时，必须确认 `cmd_sys.c` 已存在于 SDK/工程源码路径（默认位置为 `subsys/cmd/cmd_sys.c`），并且已包含进 `project.cdkproj`、未被 `ExcludeProjConfig` 排除；`prepare`/`refresh-sources` 会自动补入文件或解除排除，`build` 前必须看到 `SHELL_CMD_SYS_OK=1`。
- 本规则优先于 README 自动演示流程中关于 `prepare` 自动开启 Shell/HIF 宏的描述。
- 默认禁止为集成 `Shell` 或 `HIF` 功能而编辑工程宏文件；未得到用户明确要求时，不写入 `CONFIG_SHELL`、`CONFIG_SYS_SHELL`、`CONFIG_HIF`、HIF PHY 等宏，不添加对应源码、include 路径或链接配置。
- 工程中的“额外新增功能”包括但不限于：`CONFIG_SHELL_*`/Shell 命令、`CONFIG_SYS_SHELL`、`CONFIG_HIF_*`/HIF PHY、MMW/HIF 源码模块、CDK include/linker 配置等。
- 只有用户明确告知“需要在工程中添加 Shell/HIF 功能”时，才允许对 `prj_config.h`、`.cdkproj` 或相关工程文件进行这类新增。
- 选择 `upgrade --mode shell` 或 `upgrade --mode hif` 只是选择进入烧录模式的方式，不代表用户授权给工程新增功能宏。
- 若当前工程/固件没有对应功能，停下来询问用户，不得用 `prepare` 擅自补齐 Shell/HIF 集成。
- 在交互式操作中，修改 `prj_config.h` 前先询问用户一次。
- 如果用户选择不开启 shell，继续 `prepare`/`build`，但不开启 shell 宏对。
- HIF 自动进入还需要确认 `CONFIG_HIF` 和 HIF PHY 串口配置。

## 板级与 CDK 规则

- 工程用 `cdk` 目录存放 `project.cdkproj` 时，板级通过该 `project.cdkproj` 中的 `CONFIG_BOARD_*` 编译宏选择。合法宏名以 `platform/boards/board_config.h` 为准。
- 用户描述板级后，解析出唯一的 `CONFIG_BOARD_*` 宏，写入 `project.cdkproj` 的 `BuildConfig/Compiler` 和 `BuildConfig/Asm` 的 `Define`，不要写入 `prj_config.h`。ai_possumate 会把 `app/inc/prj_config.h` 中旧板级宏注释掉，避免重复定义；`CONFIG_SHELL`、`CONFIG_SYS_SHELL`、`CONFIG_HIF` 等功能宏仍写入 `prj_config.h`。
- 工程存在多个按板级区分的 `cdk*` 目录时，把用户板级匹配到唯一目录，并直接以该目录作为 `--config` 编译，不修改共享 `prj_config.h`。
- 无法唯一匹配宏或 CDK 目录、多个目录同板级、板级超出工程支持范围时，列出候选并请用户确认。

## 配置文件与优先级

`psmate.conf` 的 `[default]` 保存本机默认值：

```ini
[default]
sdk = D:\psic_sdk3
cdk = C:\C-Sky\CDK\cdk-make.exe
dll = D:\psic_sdk3\ai_possumate\assets\DownloadLib.dll
project = D:\psic_sdk3\project\hello_word
config = D:\psic_sdk3\project\hello_word\cdk
port = COM109
console-port = COM109
```

生效顺序：

1. 命令行参数。
2. `psmate.conf`，按 `[default]`、基础模块段、子命令段合并。
3. 环境变量。
4. 当前目录、SDK 上级目录、标准 CDK 安装路径和随包资源自动发现。

常用环境变量：

| 变量 | 用途 |
| --- | --- |
| `PSMATE_SDK_ROOT` | SDK 根目录 |
| `PSMATE_CDK` | `cdk-make.exe` 绝对路径 |
| `CDK_MAKE` | `PSMATE_CDK` 的兼容别名 |
| `PSMATE_DLL` | `DownloadLib.dll` 绝对路径 |
| `PSMATE_PYTHON` | 启动脚本使用的 `python.exe` |
| `PSMATE_CONFIG` | 替代配置文件路径 |
| `PSMATE_SKILLS` | Skill 安装目标目录 |

## 路径解析

| 占位符 | 含义 |
| --- | --- |
| `%SDK_ROOT%` | SDK 根目录 |
| `%PROJECT_PATH%` | 工程文件夹绝对路径 |
| `%CDK_DIR%` | `project.cdkproj` 所在目录 |
| `%COMPORT%` | 烧录 COM 口 |
| `%CONSOLE_COMPORT%` | 控制台串口 |
| `%HIF_COMPORT%` | HIF 串口（仅用户明确要求 HIF UART 并确认使用 COMx 时） |
| `%IMAGE%` | 固件镜像路径 |

工程解析：

1. `--project` 为绝对路径时直接使用该文件夹。
2. 当前目录位于 `project/<name>` 时使用当前目录。
3. 只有一个工程时自动选择。
4. 多个工程时列出 `PROJECT_PATHS` 并请用户确认。

CDK 解析：

1. `--config` 指定的 `project.cdkproj` 所在目录。
2. 工程下 `cdk` 目录。
3. 工程下唯一的 `cdk*` 目录。
4. 存在多个 `cdk*` 目录时，先按用户描述的板级匹配目录名；无法唯一匹配时，请用户提供 `--config`。

固件镜像解析：

1. `--image`。
2. `%PROJECT_PATH%/%CDK_DIR%/output/*.img` 中最新的镜像。

## 编译规则

- `.cdkproj` 是编译工程主文件；`.cdkws` 只用于 CDK workspace。
- 编译时使用系统 CDK 工具链，例如 `cdk-make.exe /w project.cdkws /p project.cdkproj /c <config> /d build /v`。
- 显式通过 `/p` 指定当前 `.cdkproj`。
- 不要使用 MINGW 的 `gcc`、`make` 或 `mingw32-make`。

## 从 hello_word 新建工程

```powershell
Copy-Item "%SDK_ROOT%\project\hello_word" "%SDK_ROOT%\project\hello_word_mmw_hif_demo" -Recurse
```

更新 `cdk/project.cdkws` 和 `cdk/project.cdkproj` 中的工程标识，然后：

```powershell
psmate prepare --project "%SDK_ROOT%\project\hello_word_mmw_hif_demo" --config "%SDK_ROOT%\project\hello_word_mmw_hif_demo\cdk"
psmate build --project "%SDK_ROOT%\project\hello_word_mmw_hif_demo" --config "%SDK_ROOT%\project\hello_word_mmw_hif_demo\cdk"
```

## 源码刷新与排除

```powershell
psmate refresh-sources --project %PROJECT_PATH% --config %CDK_DIR%
psmate exclude --project %PROJECT_PATH% --config %CDK_DIR% --source app\src\bad_source.c
psmate excluded --project %PROJECT_PATH% --config %CDK_DIR%
psmate unexclude --project %PROJECT_PATH% --config %CDK_DIR% --source app\src\bad_source.c
```

排除列表保存在所选 CDK 目录的 `autoburn_exclude.txt`，被排除的文件仍保留在磁盘。

## 常见问题

| 问题 | 处理 |
| --- | --- |
| 新源码未编译 | 执行 `refresh-sources` 后重新编译 |
| MMW/HIF 符号未定义 | 执行 `prepare` 添加宏、源码和链接配置 |
| Shell 已开启但 `cmd_sys.c` 未编译 | 执行 `prepare`/`refresh-sources`，确认 `project.cdkproj` 已包含 `subsys/cmd/cmd_sys.c` |
| 找不到 CDK 或误用 MINGW | 执行 `doctor`，确认 `CDK_MAKE=` 指向 `cdk-make.exe` |
| 多个 CDK 目录 | 使用 `--config` 明确 `project.cdkproj` 所在目录 |
| 无法自动进入烧录模式 | 请用户手动进入烧录模式，再执行 `burn` |
| 烧录后无输出 | 确认监控串口和波特率，重新烧录匹配工程的镜像 |
| DownloadLib 网络位置/加载报错 | 先询问用户是否允许复制并确认本地路径，再用 `burn --copy-dir <path>` 执行 |

## 红线

- 不编造 SDK 路径、工程路径、COM 口、波特率、时长或日志标记。
- 未确认必要参数前不打开串口、不修改工程文件、不执行烧录。
- `CONFIG_SHELL` 与 `CONFIG_SYS_SHELL` 必须成对开启或关闭。
- 启用 `CONFIG_SYS_SHELL` 后，若 `cmd_sys.c` 不存在或未进入 `project.cdkproj`，不得开始编译；先补齐文件或执行 `prepare`/`refresh-sources`。
- 用户未明确要求新增 Shell/HIF 功能时，不得使用 `prepare` 或其他工具向工程写入 `CONFIG_SHELL`/`CONFIG_SYS_SHELL`/`CONFIG_HIF` 等宏或添加对应源码/链接配置。
- COM/SPI 通道职责固定：烧录、Shell 进 upgrade、DownloadLib `ReBoot` 复位、串口监控使用开发板 `COMx`；HIF SPI 进 upgrade 先确认 `CONFIG_HIF_PHY_TYPE=4` 并使用本地 CH347 SPI，HIF 采集/转存同样使用 PC 的 SPI 设备，不得混用。
- 雷达复位固定使用 DownloadLib `ReBoot`，成功依据 `RESET_CODE=89` / `RESET_OK=1`；不得再使用写 SRAM `0x20` 或 BROM `0x13` 指令复位。
- 默认关闭烧录文件复制；不得自动复制，也不得在未得到用户确认时自行选择复制路径。
- 第一次下载固件时，如果开发板固件不能自动进入烧录模式，必须先请用户手动进入，再执行 `burn`。
- 只使用 CDK 工具链，把 `.cdkproj` 作为编译目标，不使用 MINGW。
- `prepare`、`build` 和 `refresh-sources` 会修改工程文件，仅在用户要求或流程需要时执行。
- 编译或烧录失败后，不继续复用旧 `.img`。
- 对外命令名保持 `psmate`，不新增 `autoburn` 作为公开命令。
