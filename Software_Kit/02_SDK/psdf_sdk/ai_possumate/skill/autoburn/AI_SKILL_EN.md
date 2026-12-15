---
name: autoburn
description: "ai_possumate English AI instructions: discover, prepare/build, enter download mode, burn/reset, monitor, HIF parsing, and installation."
lang: en
---

# ai_possumate AI Skill (English)

> **Language: English**
> `lang: en`

## Purpose

`psmate` is the public command name. `autoburn` is the Skill package name. Do not hard-code SDK paths, project paths, COM ports, or baud rates. Discover or confirm them before touching project files or hardware.

The simplest flow is defined by the first section of `README_EN.md`: extract `ai_possumate` into the SDK project directory, then let the AI read the English README and this skill, confirm the required values, and automatically compile, flash, reset, and monitor the board.

## Required Confirmation

Before `prepare`, `build`, `burn`, or `workflow`, confirm the following with the user:

- Project folder path, for example `D:\psic_sdk3\project\hello_word`.
- CDK directory: the folder that contains `project.cdkproj`, for example `...\cdk`, `...\cdk_6130_1812_cpus`, or `...\cdk_6240_cpuf`.
- Machine-recognized `COMx` ports used for flashing, console/Shell, startup, and monitoring.
- Check `CONFIG_HIF_PHY_TYPE` before HIF entry (`1`=UART, `2`=I2C, `4`=SPI); HIF SPI uses the local CH347 SPI device, and HIF collection/exporting do not use `COMx` by default.
- Baud rates: burn defaults to `921600`, Shell/LOG monitor defaults to `115200`, and HIF PHY follows the project setting.
- Whether the first download requires the user to enter download mode manually.
- Whether to reset/start the firmware automatically after flashing.
- Whether to monitor after startup, including port, duration, `--hex`, and output file.

When the user does not know a value, run `psmate discover`, `doctor`, and `ports`, report the real output, then ask for confirmation. If a required value is missing or ambiguous, ask one concise question listing only the missing values.

## Automatic Demo Flow

For the README-approved automatic flow:

1. Read `README_EN.md` and this `AI_SKILL_EN.md`.
2. Discover and confirm the SDK root, project folder path, CDK directory, and COM ports.
3. Run `prepare`/`build` and require `BUILD_OK=1`.
4. When the firmware supports automatic entry, use `upgrade --mode shell`, `upgrade --mode hif`, or `workflow --enter-mode shell/hif`.
5. On the first firmware download, if automatic entry is unavailable or fails, stop, ask the user to enter download mode manually, then continue.
6. Flash and reset/start the firmware.
7. Monitor the console or LOG UART to confirm the firmware is running.

The README-first-section request is treated as pre-approved. Do not repeat every confirmation unless a value is still unknown or a serial monitor is about to start.

## Environment Discovery

```powershell
psmate discover --json
psmate doctor
psmate ports
```

Checks:

- `SDK_ROOT` must contain both `project/` and `platform/`.
- `CDK_MAKE` must point to `cdk-make.exe`; never use MINGW `make`, `mingw32-make`, or `gcc`.
- `DOWNLOAD_DLL` must point to an existing `DownloadLib.dll`.
- `PROJECT_PATHS` must contain the project folder to compile.
- `PORTS` must contain the confirmed COM ports.

`discover --json` prints `project_paths`; prefer the full project path.

## Burn File Copy Policy

File copying is disabled by default. `psmate burn` uses the SDK
`DownloadLib.dll` and the original firmware image path directly. Do not copy
files for a normal burn, and do not select a copy path yourself.

Only copy when the user explicitly allows it and confirms a local destination.
In that case pass:

```powershell
psmate burn --project %PROJECT_PATH% --config %CDK_DIR% --port %COMPORT% --baud 921600 --copy-dir D:\path\to\local\staging
```

If `DownloadLib.dll` or the firmware image is on a UNC/network path, or the
user's PC reports a DownloadLib network-location/load error, stop before
burning. Ask the user whether copying is allowed and which local path to use,
then run `burn` with `--copy-dir`. Never copy automatically and never invent
the destination path.

## Common Commands

```powershell
psmate prepare --project %PROJECT_PATH% --config %CDK_DIR%
psmate build --project %PROJECT_PATH% --config %CDK_DIR%
psmate workflow --project %PROJECT_PATH% --config %CDK_DIR% --port %COMPORT% --baud 921600
psmate burn --project %PROJECT_PATH% --config %CDK_DIR% --port %COMPORT% --baud 921600
psmate monitor --port %COMPORT% --baud 115200 --duration 10
psmate reset --port %COMPORT% --baud 921600
psmate clean-cdk-cache --project-root %SDK_ROOT%\project --dry-run
```

Parameter notes:

- `--project`: project directory name or absolute project folder path.
- `--config`: CDK directory containing `project.cdkproj`, or a CDK build configuration name.
- `--port`: DownloadLib download COM port.
- `--console-port`: console COM port when it differs from the download port.
- `--baud`: DownloadLib baud, default `921600`.
- `--shell-baud`: console/HIF baud for automatic download entry.
- `--enter-mode shell`: use the shell `upgrade` command for download entry.
- `--enter-mode hif`: use the HIF wake and reboot handshake for download entry.
- `--dry-run`: validate only, without touching project files or opening serial ports.
- `reset`: run the bundled `tools\reset.ps1` / `reset.cmd` to perform a DownloadLib `ReBoot` reset; configure the port with `--port`.
- `clean-cdk-cache`: clean CDK build caches under `%SDK_ROOT%\project`, preserving only `after_build.sh` and `*.cdkproj`.

`--config` can be omitted when the project has exactly one CDK directory. When it has multiple CDK directories, first match the user-specified board to a directory name; ask for `--config` only when no unique match exists.

## COM And SPI Channel Responsibilities

Resolve the channel before running the flow. This rule does not change when moving to another PC, board, or tool copy:

1. Before choosing HIF upgrade entry, check `CONFIG_HIF_PHY_TYPE` in the project:
   - `1` = HIF UART; use `COMx`.
   - `2` = HIF I2C; use the actual I2C device/interface.
   - `4` = HIF SPI; use the local CH347 SPI device by default.
2. When the project macro is `4`, enter upgrade mode over CH347 SPI, never `COMx`. If the SPI path is unavailable or fails, re-read the project macro and confirm it before switching to another HIF PHY path.
3. After the board enters upgrade mode, flashing, `reset`, and monitoring switch back to the board `COMx`.
4. If Shell enters upgrade mode, the whole flow stays on `COMx`; SPI must not be mixed into that flow.
5. HIF collection and export use CH347 SPI only; UART flashing/Shell flows use `COMx` only.
   Tool entry: `python hif_tools\hif_spi_enter_upgrade.py` for wake + upgrade; check availability with `python hif_tools\hif_spi_collect.py --check`.

## Bundled Reset And Cache Cleaning

`ai_possumate\tools\reset.ps1` / `reset.cmd` are the built-in psmate reset scripts. The SDK-root `reset_com109.*` files remain for manual use and are not modified. `psmate reset` and `burn --auto-reset` call that script, which mirrors the root implementation: `DownloadLib.Download.ConnectDevice`, then `DownloadLib.DownloadApi.ReBoot`. Success requires `RESET_CODE=89` (`0x59`) and prints `RESET_OK=1`. The SRAM write `0x20` and BROM `0x13` reset path is removed.

`ai_possumate\tools\clean_cdk_cache.ps1` / `clean_cdk_cache.cmd` are standalone CDK cache-cleaning scripts; `psmate clean-cdk-cache` wraps them as a module command. It scans `cdk`/`cdk_*` directories containing `*.cdkproj` under `%SDK_ROOT%\project` and preserves only `after_build.sh` and `*.cdkproj`. Always preview a real clean with `--dry-run`, and confirm `--project-root` with the user first.

## Manual Steps

After environment discovery:

```powershell
psmate prepare --project %PROJECT_PATH% --config %CDK_DIR%
psmate build --project %PROJECT_PATH% --config %CDK_DIR%
psmate burn --project %PROJECT_PATH% --config %CDK_DIR% --port %COMPORT% --baud 921600
```

Read-back verification is enabled by default. Only pass
`--no-read-back-check` when the user explicitly chooses to skip it. A
successful enabled run prints `READ_BACK_CHECK=enabled` and
`READ_BACK_CHECK_OK=1`; a failing comparison is reported as a DownloadLib
read-back error and must not be treated as a successful burn.

Add `--dry-run` before the first burn unless the user explicitly ordered a direct flash. After a successful burn, expect `AUTO_RESET_OK=1`. To confirm runtime behavior, run:

```powershell
psmate monitor --port %COMPORT% --baud 115200 --duration 10
```

Confirm the monitor port, baud, duration, and output parameters with the user first. Do not open a serial port automatically just because build or burn finished.

## Macro Rules

`CONFIG_SHELL` and `CONFIG_SYS_SHELL` are interlocked: `prepare` always adds or keeps both together and never enables only one.

- When `CONFIG_SYS_SHELL` is enabled, confirm `cmd_sys.c` exists in the SDK/project source path (default `subsys/cmd/cmd_sys.c`) and is included in `project.cdkproj` without `ExcludeProjConfig`; `prepare`/`refresh-sources` add the file or remove the exclusion, and build must report `SHELL_CMD_SYS_OK=1` first.
- This rule overrides any README automatic-flow language that says `prepare` enables Shell/HIF macros by default.
- By default, do not add Shell or HIF features to a project. Unless the user explicitly asks to add either feature, do not write `CONFIG_SHELL`, `CONFIG_SYS_SHELL`, `CONFIG_HIF`, HIF PHY macros, matching sources, include paths, or linker settings.
- Additional project features include but are not limited to: `CONFIG_SHELL_*`/Shell commands, `CONFIG_SYS_SHELL`, `CONFIG_HIF_*`/HIF PHY, MMW/HIF source modules, and CDK include/linker settings.
- Only edit `prj_config.h`, `.cdkproj`, or related project files to add Shell/HIF functionality after the user explicitly asks.
- Choosing `upgrade --mode shell` or `upgrade --mode hif` only selects how to enter download mode; it is not authorization to add feature macros.
- If the current project/firmware lacks the selected feature, stop and ask the user; do not run `prepare` to add the Shell/HIF integration without authorization.
- In interactive work, ask the user once before modifying `prj_config.h`.
- If the user declines shell macros, continue `prepare`/`build` without enabling the shell pair.
- For HIF entry, also confirm `CONFIG_HIF` and the HIF PHY UART configuration.

## Board And CDK Rules

- When a project stores `project.cdkproj` in a `cdk` directory, the board is selected by the `CONFIG_BOARD_*` compile macros in that `project.cdkproj`. Use `platform/boards/board_config.h` as the source of valid macro names.
- After the user describes the board, resolve one matching `CONFIG_BOARD_*` macro and write it into the `Define` entries under `BuildConfig/Compiler` and `BuildConfig/Asm` in `project.cdkproj`; do not put board macros in `prj_config.h`. ai_possumate comments out old board macros in `app/inc/prj_config.h` to prevent duplicate definitions. Feature macros such as `CONFIG_SHELL`, `CONFIG_SYS_SHELL`, and `CONFIG_HIF` stay in `prj_config.h`.
- When the project has multiple board-specific `cdk*` directories, match the user board to exactly one directory and compile with that directory as `--config` without modifying the shared `prj_config.h`.
- If no unique macro or CDK directory matches, multiple directories map to the same board, or the board is outside the project's supported set, list the candidates and ask the user.

## Configuration And Priority

`psmate.conf` stores machine defaults under `[default]`:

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

Effective priority:

1. Command-line arguments.
2. `psmate.conf`, merged as `[default]`, base module section, then subcommand section.
3. Environment variables.
4. Automatic discovery from cwd, SDK parents, standard CDK install paths, and bundled assets.

Common environment variables:

| Variable              | Purpose                                  |
| --------------------- | ---------------------------------------- |
| `PSMATE_SDK_ROOT` | SDK root                                 |
| `PSMATE_CDK`      | absolute `cdk-make.exe` path             |
| `CDK_MAKE`            | compatibility alias for `PSMATE_CDK` |
| `PSMATE_DLL`      | absolute `DownloadLib.dll` path          |
| `PSMATE_PYTHON`   | `python.exe` used by launchers           |
| `PSMATE_CONFIG`   | alternate config path                    |
| `PSMATE_SKILLS`   | Skill install destination                |

## Path Resolution

| Placeholder         | Meaning                                                                            |
| ------------------- | ---------------------------------------------------------------------------------- |
| `%SDK_ROOT%`        | SDK root                                                                           |
| `%PROJECT_PATH%`    | absolute project folder path                                                       |
| `%CDK_DIR%`         | folder containing `project.cdkproj`                                                |
| `%COMPORT%`         | download COM port                                                                  |
| `%CONSOLE_COMPORT%` | console COM port                                                                   |
| `%HIF_COMPORT%`     | HIF COM port (only when the user explicitly requests HIF UART and confirms `COMx`) |
| `%IMAGE%`           | firmware image path                                                                |

Project resolution:

1. Use the absolute folder directly when `--project` is an absolute path.
2. Use the current directory when inside `project/<name>`.
3. Use the only project when exactly one exists.
4. List `PROJECT_PATHS` and ask the user when multiple projects exist.

CDK resolution:

1. Use the `project.cdkproj` directory passed with `--config`.
2. Use the `cdk` directory under the project.
3. Use the only `cdk*` directory under the project.
4. With multiple `cdk*` directories, first match the user-specified board to a directory name; ask the user for `--config` only when no unique match exists.

Firmware image resolution:

1. Use `--image`.
2. Use the newest `%PROJECT_PATH%/%CDK_DIR%/output/*.img`.

## Build Rules

- `.cdkproj` is the compile source of truth; `.cdkws` is only the CDK workspace container.
- Invoke the system CDK tool, for example `cdk-make.exe /w project.cdkws /p project.cdkproj /c <config> /d build /v`.
- Pass `/p` explicitly to the active `.cdkproj`.
- Never use MINGW `gcc`, `make`, or `mingw32-make` as the build chain.

## New Project From hello_word

```powershell
Copy-Item "%SDK_ROOT%\project\hello_word" "%SDK_ROOT%\project\hello_word_mmw_hif_demo" -Recurse
```

Update the project identity in `cdk/project.cdkws` and `cdk/project.cdkproj`, then:

```powershell
psmate prepare --project "%SDK_ROOT%\project\hello_word_mmw_hif_demo" --config "%SDK_ROOT%\project\hello_word_mmw_hif_demo\cdk"
psmate build --project "%SDK_ROOT%\project\hello_word_mmw_hif_demo" --config "%SDK_ROOT%\project\hello_word_mmw_hif_demo\cdk"
```

## Source Refresh And Exclusion

```powershell
psmate refresh-sources --project %PROJECT_PATH% --config %CDK_DIR%
psmate exclude --project %PROJECT_PATH% --config %CDK_DIR% --source app\src\bad_source.c
psmate excluded --project %PROJECT_PATH% --config %CDK_DIR%
psmate unexclude --project %PROJECT_PATH% --config %CDK_DIR% --source app\src\bad_source.c
```

The exclusion list is stored in `autoburn_exclude.txt` inside the selected CDK directory. Keep excluded files on disk.

## Troubleshooting

| Problem                                 | Resolution                                                                                             |
| --------------------------------------- | ------------------------------------------------------------------------------------------------------ |
| New sources are not compiled            | Run `refresh-sources`, then rebuild                                                                    |
| MMW/HIF symbols are undefined           | Run `prepare` to add macros, sources, and linker settings                                              |
| Shell enabled but `cmd_sys.c` not compiled | Run `prepare`/`refresh-sources`; confirm `project.cdkproj` includes `subsys/cmd/cmd_sys.c`          |
| CDK not found or MINGW selected         | Run `doctor`; confirm `CDK_MAKE=` points to `cdk-make.exe`                                             |
| Multiple CDK directories                | Pass the `project.cdkproj` directory with `--config`                                                   |
| Board cannot auto-enter download mode   | Ask the user to enter download mode manually, then run `burn`                                          |
| No UART output after burn               | Confirm monitor port and baud, then flash the matching project image                                   |
| DownloadLib network-location/load error | Ask the user whether copying is allowed and which local path to use, then run `burn --copy-dir <path>` |

## Guardrails

- Do not invent SDK paths, project paths, COM ports, baud rates, durations, or log markers.
- Do not open serial ports, modify project files, or flash before the required values are confirmed.
- `CONFIG_SHELL` and `CONFIG_SYS_SHELL` must be enabled or disabled together.
- After enabling `CONFIG_SYS_SHELL`, do not build unless `cmd_sys.c` exists and is included in `project.cdkproj`; fix the source list or run `prepare`/`refresh-sources` first.
- Unless the user explicitly asks to add Shell/HIF functionality, never use `prepare` or another step to write `CONFIG_SHELL`, `CONFIG_SYS_SHELL`, `CONFIG_HIF`, or related source/linker configuration into the project.
- COM/SPI channel rules are fixed: flashing, Shell upgrade entry, DownloadLib `ReBoot` reset, and monitoring use the board `COMx`; HIF SPI upgrade entry first confirms `CONFIG_HIF_PHY_TYPE=4` and uses the local CH347 SPI device. HIF collection and exporting use CH347 SPI and must not be mixed with `COMx`.
- The radar reset flow is fixed to `DownloadLib.DownloadApi.ReBoot` via `COMx`; success requires `RESET_CODE=89` / `RESET_OK=1`. The SRAM write `0x20` and BROM `0x13` reset path is removed.
- Burn file copying is disabled by default; never copy automatically or choose the copy destination without user confirmation.
- On the first firmware download, if the board firmware cannot auto-enter download mode, require the user to enter download mode manually before `burn`.
- Compile only with the CDK toolchain and `.cdkproj` as the project target.
- `prepare`, `build`, and `refresh-sources` modify project files; run them only when requested or required by the workflow.
- Do not reuse an old `.img` after a failed build or burn.
- Keep the external command name `psmate`; do not introduce `autoburn` as a new public command.
