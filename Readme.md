# RS6x_7x mmWave SDK

![SDK](https://img.shields.io/github/v/release/possumic/RS6x_7x_mmWave_sdk?style=flat-square&label=SDK)
![platform](https://img.shields.io/badge/platform-RS6x%20%7C%20RS7x-lightgrey?style=flat-square)
![docs](https://img.shields.io/badge/docs-English%20%7C%20%E4%B8%AD%E6%96%87-orange?style=flat-square)

<a id="english"></a>

> Language: **English** · [中文](#中文)

Official Possumic mmWave radar SDK for RS6x / RS7x SoCs — documentation, host tools, firmware images and a clean, versioned release workflow.

| Get started | Resources |
| --- | --- |
| **[Download latest SDK](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest)** · **[Quick Start](docs/QUICK_START_EN.md)** · **[CDK environment](docs/CDK_ENVIRONMENT_EN.md)** | **[AI Possumate](#ai-possumate-en)** · [Release Notes](Release_Notes.md#english) · [Package layout](docs/PACKAGE_LAYOUT_EN.md) · [Partner resources](docs/PARTNER_RESOURCES.md) |

---

## Latest release

| Item | Value |
| --- | --- |
| SDK version | **V2.1.3** |
| Internal ID | `V2.1.3_R0.0_M0.0.0.0` |
| Released | 2026-11-26 |
| Full package | [`RS6x_7x_mmWave_sdk_V2.1.3.zip`](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest/download/RS6x_7x_mmWave_sdk_V2.1.3.zip) |
| Release notes | [Release Notes (English)](Release_Notes.md#english) |

> The SDK is distributed as a GitHub Release asset because the archive contains an embedded Python environment, desktop tools and firmware images. Git clones stay small, and every version remains directly downloadable.

## Get started

1. Download the latest release archive.
2. Install the CDK IDE (C-Sky Development Kit V2.24.11) — download link and setup steps in [CDK environment](docs/CDK_ENVIRONMENT_EN.md).
3. Extract it to a path without non-ASCII characters or spaces.
4. Read the Evaluation Quick Start Guide in `Software_Kit/01_Document/EN`.
5. Install the USB serial driver from `Software_Kit/03_Tool/USB Serial Driver`.
6. Configure the radar with RadarDebugTool and visualize points with RadarAnalysisTool.
7. Start development from `Software_Kit/02_SDK/psdf_sdk/project`.

<a id="ai-possumate-en"></a>

## AI Possumate

[AI Possumate](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_EN.md) is an automation toolkit for building, flashing and debugging Possumic SDK projects with an AI agent. It is included in the SDK archive; download the archive from [Releases](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest).

- [English guide](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_EN.md)
- [Chinese guide](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_CN.md)
- [Tool release notes](Software_Kit/02_SDK/psdf_sdk/ai_possumate/ReleaseNote_EN.md)

## Support

- Report bugs and documentation issues through [GitHub Issues](https://github.com/possumic/RS6x_7x_mmWave_sdk/issues). Include SDK version, chip model, tool version, OS and logs.
- Documentation fixes and example improvements are welcome via Pull Requests.
- Product and technical resources: [possumic.com](https://www.possumic.com/en/product).

## Partner resources

Production test guides and the production test tool are NDA-restricted and are **not available from this public repository or public Releases** (radome design guides and mechanical clearance models are now included in the public SDK package). NDA partners may request access through the official business channel:

- Business email: **sales@possumic.com**
- Contact form: <https://www.possumic.com/en/contact#ct15>

For details see [docs/CONFIDENTIAL_RESOURCES_EN.md](docs/CONFIDENTIAL_RESOURCES_EN.md).


---

## 中文

![SDK](https://img.shields.io/github/v/release/possumic/RS6x_7x_mmWave_sdk?style=flat-square&label=SDK)
![platform](https://img.shields.io/badge/platform-RS6x%20%7C%20RS7x-lightgrey?style=flat-square)
![docs](https://img.shields.io/badge/docs-%E4%B8%AD%E6%96%87%20%7C%20English-orange?style=flat-square)

> Language: [English](#english) · **中文**

正和微芯（Possumic）官方毫米波雷达 SDK：面向 RS6x / RS7x 系列芯片，提供文档、上位机工具、固件镜像和清晰的发版流程。

| 快速开始 | 参考资源 |
| --- | --- |
| **[下载最新版 SDK](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest)** · **[快速上手](docs/QUICK_START.md)** · **[CDK 开发环境](docs/CDK_ENVIRONMENT.md)** | **[AI Possumate](#ai-possumate-cn)** · [版本说明](Release_Notes.md#中文说明) · [包结构说明](docs/PACKAGE_LAYOUT.md) · [商务会员文件](docs/PARTNER_RESOURCES.md) |

### 当前版本

| 项目 | 内容 |
| --- | --- |
| SDK 版本 | **V2.1.3** |
| 内部版本标识 | `V2.1.3_R0.0_M0.0.0.0` |
| 发布日期 | 2026-11-26 |
| 完整发布包 | [`RS6x_7x_mmWave_sdk_V2.1.3.zip`](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest/download/RS6x_7x_mmWave_sdk_V2.1.3.zip) |
| 版本说明 | [Release_Notes.md](Release_Notes.md) |

> SDK 压缩包包含嵌入式 Python 环境、桌面工具和固件镜像，因此通过 GitHub Release 发布。Git clone 保持轻量，每个版本都能直接下载。

### 快速上手

1. 下载 [最新 Release 压缩包](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest)；
2. 安装 CDK IDE（C-Sky Development Kit V2.24.11），下载链接与安装步骤见 [CDK 开发环境](docs/CDK_ENVIRONMENT.md)；
3. 解压到**不含中文和空格**的路径，例如 `D:\Possumic\RS6x_7x_mmWave_sdk_V2.1.3`；
4. 先读 `Software_Kit/01_Document/CN` 中的《RS6x_7x_毫米波雷达评估_快速入门》文档；
5. 安装 `Software_Kit/03_Tool/USB Serial Driver` 下的串口驱动，连接模块；
6. 使用 `RadarDebugTool` 配置参数，使用 `RadarAnalysisTool` 观察点云；
7. 开发代码从 `Software_Kit/02_SDK/psdf_sdk/project` 开始，API 详见 SDK 参考手册。

<a id="ai-possumate-cn"></a>

### AI Possumate

[AI Possumate](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_CN.md) 是面向 Possumic SDK 工程的自动化工具包，可由 AI Agent 协助完成编译、烧录、复位与 HIF 数据分析。工具随 SDK 发布包提供，请从 [Releases](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) 下载完整包后使用。

- [英文手册](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_EN.md)
- [中文手册](Software_Kit/02_SDK/psdf_sdk/ai_possumate/README_CN.md)
- [工具发布说明](Software_Kit/02_SDK/psdf_sdk/ai_possumate/ReleaseNote_CN.md)

### 受限资料（Partner Resources）

量产测试指南和产测工具属于 NDA 受控资料，**不在公开仓库或公开 Release 中提供下载**（天线罩设计指南与结构 clearance 模型已随公开 SDK 包提供）。已签署 NDA 的客户/合作伙伴请通过官方商务渠道申请访问权限：

- 商务邮箱：**sales@possumic.com**
- 官网表单：<https://www.possumic.com/en/contact#ct15>

详情见 [docs/CONFIDENTIAL_RESOURCES.md](docs/CONFIDENTIAL_RESOURCES.md)。

### 获取帮助与贡献

- 使用问题、Bug 和文档纠错请提交 [Issue](https://github.com/possumic/RS6x_7x_mmWave_sdk/issues)，并附上 SDK 版本、芯片型号、工具版本、操作系统和日志；
- 文档改进和示例补充欢迎提交 Pull Request；
- 产品资料与技术支持入口：[possumic.com](https://www.possumic.com/)。
