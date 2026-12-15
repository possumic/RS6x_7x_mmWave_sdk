# RS6x_7x mmWave SDK

![SDK](https://img.shields.io/github/v/release/possumic/RS6x_7x_mmWave_sdk?style=flat-square&label=SDK)
![platform](https://img.shields.io/badge/platform-RS6x%20%7C%20RS7x-lightgrey?style=flat-square)
![docs](https://img.shields.io/badge/docs-English%20%7C%20%E4%B8%AD%E6%96%87-orange?style=flat-square)

<a id="english"></a>

> Language: **English** · [中文](#中文)

Official Possumic mmWave radar SDK for RS6x / RS7x SoCs — documentation, host tools, firmware images and a clean, versioned release workflow.

**[Download latest SDK](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest)** · **[Quick Start](docs/QUICK_START_EN.md)** · **[AI Possumate](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_EN.md)** · **[Supported devices](docs/SUPPORTED_DEVICES_EN.md)** · **[CDK environment](docs/CDK_ENVIRONMENT_EN.md)** · [Release Notes](Release_Notes.md#english)

---

## Why this SDK

- **Complete package**: SDK source, documentation, host tools and firmware images in one release archive.
- **Multi-chip support**: RS6130, RS6240, RS6241 and RS7241 with evaluation boards and samples.
- **Developer-friendly**: lightweight Git history; large binaries are distributed through GitHub Releases.
- **Controlled access**: NDA-restricted engineering resources are handled in a private repository, not in this public space.

## Latest release

| Item | Value |
| --- | --- |
| SDK version | **V2.1.3** |
| Internal ID | `V2.1.3_R0.0_M0.0.0.0` |
| Released | 2026-11-26 |
| Full package | [`RS6x_7x_mmWave_sdk_V2.1.3.zip`](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest/download/RS6x_7x_mmWave_sdk_V2.1.3.zip) |
| Release notes | [Release Notes (English)](Release_Notes.md#english) |
| Checksums | [SHA256SUMS](metadata/SHA256SUMS) · [version.json](metadata/version.json) |

> The SDK is distributed as a GitHub Release asset because the archive contains an embedded Python environment, desktop tools and firmware images. Git clones stay small, and every version remains directly downloadable.

## Supported devices

| Series | Modules / boards | Notes |
| --- | --- | --- |
| RS6130 | MRS6130-P1806 / MRS6130-P1812 · MRS6130-AIP-DEV-V1 | Quick start, hardware design, datasheets |
| RS6240 | MRS6240-P2512 · MRS6240-AIP-DEV-V1 | Point-cloud tools and evaluation |
| RS6241 | MRS6241-P2828-M62 / MRS6241-P2840-M81 · MRSx241-DEV-V1 | AB frame, obstacle avoidance |
| RS7241 | MRS7241-P2828-M62 / MRS7241-P2840-M81 · MRSx241-DEV-V1 | AB frame, obstacle avoidance, Linux host sample |

Full matrix and document index: [Supported devices](docs/SUPPORTED_DEVICES_EN.md).

## Get started

1. Download the latest release archive.
2. Extract it to a path without non-ASCII characters or spaces.
3. Read the Evaluation Quick Start Guide in `Software_Kit/01_Document/EN`.
4. Install the USB serial driver from `Software_Kit/03_Tool/USB Serial Driver`.
5. Configure the radar with RadarDebugTool and visualize points with RadarAnalysisTool.
6. Start development from `Software_Kit/02_SDK/psdf_sdk/project`.

<details>
<summary>Verify the download (optional — for production or suspect sources)</summary>

Most users can extract and use the archive directly. Verify only if a download was interrupted, the file came from a third-party mirror, or a production environment requires a traceable record. Compare the file fingerprint against the official value:

- Official checksums: [SHA256SUMS](metadata/SHA256SUMS) · [version.json](metadata/version.json)
- Windows PowerShell: `Get-FileHash -Algorithm SHA256 <filename>`
- Linux / macOS / Git Bash: `sha256sum <filename>`

Match the result against SHA256SUMS to confirm the file is intact and unmodified.

</details>

## AI Possumate

[AI Possumate](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_EN.md) is an automation toolkit for building, flashing and debugging Possumic SDK projects with an AI agent. It is included in the SDK archive; download the archive from [Releases](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest).

- [English guide](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_EN.md)
- [Chinese guide](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_CN.md)
- [Tool release notes](Software_Kit/02_SDK/psdf_sdk/ai_possumate/ReleaseNote_EN.md)

## Documentation

| Start here | Reference |
| --- | --- |
| [Quick Start](docs/QUICK_START_EN.md) | [Supported devices](docs/SUPPORTED_DEVICES_EN.md) |
| [CDK environment](docs/CDK_ENVIRONMENT_EN.md) | [Package layout](docs/PACKAGE_LAYOUT_EN.md) |
| [Release Notes](Release_Notes.md#english) | [Release policy](docs/RELEASING_EN.md) |
| [AI Possumate](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_EN.md) | [Partner file index](docs/PARTNER_RESOURCES.md) |
| [Partner resources](docs/CONFIDENTIAL_RESOURCES_EN.md) | [Code of conduct](docs/CODE_OF_CONDUCT.md) |

## Support

- Report bugs and documentation issues through [GitHub Issues](https://github.com/possumic/RS6x_7x_mmWave_sdk/issues). Include SDK version, chip model, tool version, OS and logs.
- Documentation fixes and example improvements are welcome via Pull Requests.
- Product and technical resources: [possumic.com](https://www.possumic.com/en/product).

## Partner resources

Structure clearance files, radome design guides, production test guides and the production test tool are NDA-restricted and are **not available from this public repository or public Releases**. NDA partners may request access through the official business channel:

- Business email: **sales@possumic.com**
- Contact form: <https://www.possumic.com/en/contact#ct15>

See [docs/CONFIDENTIAL_RESOURCES_EN.md](docs/CONFIDENTIAL_RESOURCES_EN.md) and the [partner file index](docs/PARTNER_RESOURCES.md) for details.


---

## 中文

![SDK](https://img.shields.io/github/v/release/possumic/RS6x_7x_mmWave_sdk?style=flat-square&label=SDK)
![platform](https://img.shields.io/badge/platform-RS6x%20%7C%20RS7x-lightgrey?style=flat-square)
![docs](https://img.shields.io/badge/docs-%E4%B8%AD%E6%96%87%20%7C%20English-orange?style=flat-square)

> Language: [English](#english) · **中文**

正和微芯（Possumic）官方毫米波雷达 SDK：面向 RS6x / RS7x 系列芯片，提供文档、上位机工具、固件镜像和清晰的发版流程。

**[下载最新版 SDK](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest)** · **[快速开始](docs/QUICK_START.md)** · **[AI Possumate](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_CN.md)** · **[支持的型号](docs/SUPPORTED_DEVICES.md)** · **[CDK 开发环境](docs/CDK_ENVIRONMENT.md)** · [发布说明](Release_Notes.md)

### 核心亮点

- **完整交付**：SDK 源码、文档、上位机工具与固件镜像集中在同一发布包；
- **多芯片支持**：覆盖 RS6130、RS6240、RS6241、RS7241，配套评估板与示例；
- **开发者友好**：Git 仓库保持轻量，大体积二进制通过 GitHub Releases 分发；
- **受控资料分离**：NDA 工程资料在私有仓库单独分发，不放进公开空间。

### 当前版本

| 项目 | 内容 |
| --- | --- |
| SDK 版本 | **V2.1.3** |
| 内部版本标识 | `V2.1.3_R0.0_M0.0.0.0` |
| 发布日期 | 2026-11-26 |
| 完整发布包 | [`RS6x_7x_mmWave_sdk_V2.1.3.zip`](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest/download/RS6x_7x_mmWave_sdk_V2.1.3.zip) |
| 版本说明 | [Release_Notes.md](Release_Notes.md) |
| 校验值 | [SHA256SUMS](metadata/SHA256SUMS) · [version.json](metadata/version.json) |

> SDK 压缩包包含嵌入式 Python 环境、桌面工具和固件镜像，因此通过 GitHub Release 发布。Git clone 保持轻量，每个版本都能直接下载。

### 支持的型号

| 芯片系列 | 代表模组 / 开发板 | 相关说明 |
| --- | --- | --- |
| RS6130 | MRS6130-P1806 / MRS6130-P1812 · MRS6130-AIP-DEV-V1 | 快速入门、硬件设计、数据手册 |
| RS6240 | MRS6240-P2512 · MRS6240-AIP-DEV-V1 | 点云工具与评估 |
| RS6241 | MRS6241-P2828-M62 / MRS6241-P2840-M81 · MRSx241-DEV-V1 | AB 帧、避障示例 |
| RS7241 | MRS7241-P2828-M62 / MRS7241-P2840-M81 · MRSx241-DEV-V1 | AB 帧、避障示例、Linux Host Sample |

完整清单和文档索引见 [docs/SUPPORTED_DEVICES.md](docs/SUPPORTED_DEVICES.md)。

### 快速上手

1. 下载 [最新 Release 压缩包](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest)；
2. 解压到**不含中文和空格**的路径，例如 `D:\Possumic\RS6x_7x_mmWave_sdk_V2.1.3`；
3. 先读 `Software_Kit/01_Document/CN` 或 `EN` 中的 **Evaluation Quick Start Guide**；
4. 安装 `Software_Kit/03_Tool/USB Serial Driver` 下的串口驱动，连接模块；
5. 使用 `RadarDebugTool` 配置参数，使用 `RadarAnalysisTool` 观察点云；
6. 开发代码从 `Software_Kit/02_SDK/psdf_sdk/project` 开始，API 详见 SDK 参考手册。

<details>
<summary>校验下载文件是否完整（可选，量产或来源存疑时再做）</summary>

普通用户下载后直接解压使用即可，无需校验。如果下载中途中断、文件来自第三方镜像，或量产环境需要留痕，可比对文件指纹确认与官方发布的一致：

- 官方校验值：[SHA256SUMS](metadata/SHA256SUMS) · [version.json](metadata/version.json)
- Windows PowerShell：`Get-FileHash -Algorithm SHA256 <文件名>`
- Linux / macOS / Git Bash：`sha256sum <文件名>`

把得到的结果与 SHA256SUMS 中的值比对，一致即说明文件完整未被改动。

</details>

### AI Possumate

[AI Possumate](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_CN.md) 是面向 Possumic SDK 工程的自动化工具包，可由 AI Agent 协助完成编译、烧录、复位与 HIF 数据分析。工具随 SDK 发布包提供，请从 [Releases](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) 下载完整包后使用。

- [英文手册](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_EN.md)
- [中文手册](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_CN.md)
- [工具发布说明](Software_Kit/02_SDK/psdf_sdk/ai_possumate/ReleaseNote_CN.md)

### 文档导航

| 入门 | 参考 |
| --- | --- |
| [快速开始](docs/QUICK_START.md) | [支持的型号](docs/SUPPORTED_DEVICES.md) |
| [CDK 开发环境](docs/CDK_ENVIRONMENT.md) | [软件包结构](docs/PACKAGE_LAYOUT.md) |
| [发布说明](Release_Notes.md) | [发布与版本规范](docs/RELEASING.md) |
| [AI Possumate](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_CN.md) | [商务会员文件索引](docs/PARTNER_RESOURCES.md) |
| [受限资料申请](docs/CONFIDENTIAL_RESOURCES.md) | [行为准则](docs/CODE_OF_CONDUCT.md) |

### 受限资料（Partner Resources）

结构 clearance 模型、天线罩设计指南、量产测试指南和产测工具属于 NDA 受控资料，**不在公开仓库或公开 Release 中提供下载**。已签署 NDA 的客户/合作伙伴请通过官方商务渠道申请访问权限：

- 商务邮箱：**sales@possumic.com**
- 官网表单：<https://www.possumic.com/en/contact#ct15>

详情见 [docs/CONFIDENTIAL_RESOURCES.md](docs/CONFIDENTIAL_RESOURCES.md) 和 [商务会员文件索引](docs/PARTNER_RESOURCES.md)。

### 获取帮助与贡献

- 使用问题、Bug 和文档纠错请提交 [Issue](https://github.com/possumic/RS6x_7x_mmWave_sdk/issues)，并附上 SDK 版本、芯片型号、工具版本、操作系统和日志；
- 文档改进和示例补充欢迎提交 Pull Request；
- 产品资料与技术支持入口：[possumic.com](https://www.possumic.com/)。

