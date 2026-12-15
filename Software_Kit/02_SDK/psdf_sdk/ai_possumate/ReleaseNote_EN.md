# ai_possumate Release Note (English)

> **Language: English**
> `lang: en`

## This Version

- `psmate` is the unified entry; first-level commands invoke the modules.
- `--project` accepts a project directory name or an absolute project folder path.
- `--config` selects the CDK directory that contains `project.cdkproj`.
- `discover --json` prints `project_paths` so the full project path can be used.
- All content Markdown documents are split into Chinese and English versions.
- Compilation targets `.cdkproj` and uses the system CDK toolchain only.
- `CONFIG_SHELL` and `CONFIG_SYS_SHELL` are enabled together.
- Source refresh preserves the project's `ExcludeProjConfig` directories and enables only detected HIF/MMW modules.
- On the first firmware download, if the board firmware cannot auto-enter download mode, the user must enter download mode manually.
- Added the `reset` module, which runs the bundled `tools\reset.ps1` / `reset.cmd` through `DownloadLib.DownloadApi.ReBoot` while keeping the SDK-root `reset_com109.*` scripts unchanged.
- Removed the `brom-send` SRAM write / `0x13` BROM reset path; `reset` now uses DownloadLib `ReBoot`.
- Added the `clean-cdk-cache` module to clean CDK build caches while preserving `after_build.sh` and `*.cdkproj`.

## Bundled Modules

```text
modules/
  workflow/     standard release flow
  upgrade/      enter download mode
  burn/         flash firmware
  reset/        DownloadLib reset
  clean_cdk_cache/ CDK cache cleaning
  hif/          send, enter, parse HIF
  monitor/      UART monitor
  datarecord/   
  dataparse/    
```

## Document Map

- [User Guide (Chinese)](README_CN.md)
- [User Guide (English)](README_EN.md)
- [AI Skill (Chinese)](skill/autoburn/AI_SKILL_CN.md)
- [AI Skill (English)](skill/autoburn/AI_SKILL_EN.md)
- [Default config](psmate.conf)
