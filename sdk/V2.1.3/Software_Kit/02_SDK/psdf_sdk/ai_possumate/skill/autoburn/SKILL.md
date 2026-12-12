---
name: autoburn
description: "Use this skill for PSIC/RS6x/7x mmWave SDK firmware automation with ai_possumate: environment discovery, prepare/build, CDK workspace handling, enter upgrade mode, DownloadLib burn, reset/start, serial/HIF monitoring, HIF capture and parsing, and DataCube extraction. Trigger when asked to build, flash, burn, upgrade, reset, monitor, or analyze mmWave SDK projects, or anytime ai_possumate/autoburn startup must be diagnosed."
---

# ai_possumate Autoburn

`psmate` is the public command. `autoburn` is the skill package name.

## Startup and diagnosis

- Run `psmate doctor` with the SDK root active. Confirm `SDK_ROOT`, `CDK_MAKE`, `DOWNLOAD_DLL`, ports, and project paths before touching hardware or project files.
- If `CDK_MAKE` is missing, find `cdk-make.exe`, add it to the machine configuration, and run `psmate --cdk <cdk-make.exe> doctor`.
- Put global options such as `--cdk`, `--sdk`, and `--dll` before the subcommand, not after it.

## Required confirmations

Before `prepare`, `build`, `burn`, or `workflow`, confirm:

- Project folder and `project.cdkproj`/CDK directory.
- Board and `CONFIG_BOARD_*` macro.
- Burn/control `COMx` port, shell/control port, and baud rates.
- HIF PHY type and whether the board can enter download mode automatically.
- Whether to reset/start after burn and whether to monitor startup.

## Standard flow

1. Discover with `psmate discover --json`, `psmate doctor`, and `psmate ports`.
2. Confirm required values with the user.
3. Run `prepare`, then `build`, or run `workflow` for the end-to-end flow.
4. Flash with `burn`, enter download mode with `upgrade`, and reset/start with `reset`.
5. Verify startup with `monitor` or HIF capture and report the real logs/results.

## Detailed rules

- Read `AI_SKILL_CN.md` for the full Chinese workflow rules.
- Read `AI_SKILL_EN.md` for the full English workflow rules.
- Do not hard-code SDK roots, project paths, CDK directories, COM ports, or baud rates unless the user explicitly provides them.
