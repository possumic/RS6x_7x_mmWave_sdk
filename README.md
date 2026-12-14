# RS6x_7x mmWave SDK

![version](https://img.shields.io/badge/SDK-v2.1.3-blue)
![license](https://img.shields.io/badge/license-MIT-green)
![platform](https://img.shields.io/badge/platform-RS6x%20%7C%20RS7x-lightgrey)
![language](https://img.shields.io/badge/docs-English%20%7C%20%E4%B8%AD%E6%96%87-orange)

<a id="english"></a>

> Language: **English** · [中文](#中文)

Official Possumic mmWave radar SDK repository for the RS6x / RS7x SoC family: software packages, documentation, tools, firmware images and release history.

[中文](#中文) · [Download latest SDK](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) · [CDK Environment](docs/CDK_ENVIRONMENT_EN.md) · [Quick Start](docs/QUICK_START_EN.md) · [Release Notes](Release%20Notes.md#english) · [Release Policy](docs/RELEASING_EN.md)

## Current release

| Item | Value |
| --- | --- |
| SDK version | **V2.1.3** |
| Internal ID | `V2.1.3_R0.0_M0.0.0.0` |
| Released | 2026-11-26 |
| Full package | [`RS6x_7x_mmWave_sdk_V2.1.3.zip`](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest/download/RS6x_7x_mmWave_sdk_V2.1.3.zip) |
| Release notes | [Release Notes (English)](Release%20Notes.md#english) |
| Checksum | [SHA256SUMS](metadata/SHA256SUMS) · [version.json](metadata/version.json) |

The full SDK archive is distributed as a [GitHub Release](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) asset because it contains an embedded Python environment, desktop tools and firmware images. This keeps Git clones small and every version directly downloadable.

## Get started

1. Download the latest release archive.
2. Extract it to a path without non-ASCII characters or spaces.
3. Read the Evaluation Quick Start Guide in `Software_Kit/01_Document/EN`.
4. Install the USB serial driver from `Software_Kit/03_Tool/USB Serial Driver`.
5. Configure the radar with RadarDebugTool and visualize points with RadarAnalysisTool.
6. Start development from `Software_Kit/02_SDK/psdf_sdk/project`.

Need the development IDE? See [CDK Environment](docs/CDK_ENVIRONMENT_EN.md). For details see [Quick Start](docs/QUICK_START_EN.md) and [Package Layout](docs/PACKAGE_LAYOUT_EN.md).

<details>
<summary>Verify the download (optional — for production or suspect sources)</summary>

Most users can extract and use the archive directly. Verify only if a download was interrupted, the file came from a third-party mirror, or a production environment requires a traceable record. Compare the file fingerprint against the official value:

- Official checksums: [SHA256SUMS](metadata/SHA256SUMS) · [version.json](metadata/version.json)
- Windows PowerShell: `Get-FileHash -Algorithm SHA256 <filename>`
- Linux / macOS / Git Bash: `sha256sum <filename>`

Match the result against SHA256SUMS to confirm the file is intact and unmodified.

</details>

## Repository guide

- [Supported devices](docs/SUPPORTED_DEVICES_EN.md)
- [Package layout](docs/PACKAGE_LAYOUT_EN.md)
- [CDK development environment](docs/CDK_ENVIRONMENT_EN.md)
- [Release and versioning policy](docs/RELEASING_EN.md)
- [Code of conduct](docs/CODE_OF_CONDUCT.md)
- [Product portal](https://www.possumic.com/en/product)

```text
.
├── README.md                 # Primary README (English first, 中文 below)
├── README_EN.md              # English-only README
├── Release Notes.md          # Official release notes (English first, bilingual)
├── LICENSE                   # MIT License
├── metadata/
│   ├── SHA256SUMS            # Release package checksums
│   └── version.json          # Machine-readable release metadata
├── docs/
│   ├── QUICK_START.md / QUICK_START_EN.md
│   ├── PACKAGE_LAYOUT.md / PACKAGE_LAYOUT_EN.md
│   ├── SUPPORTED_DEVICES.md / SUPPORTED_DEVICES_EN.md
│   ├── RELEASING.md / RELEASING_EN.md
│   ├── CDK_ENVIRONMENT.md / CDK_ENVIRONMENT_EN.md
│   ├── CODE_OF_CONDUCT.md    # English-first bilingual code of conduct
│   └── CONFIDENTIAL_RESOURCES.md / CONFIDENTIAL_RESOURCES_EN.md
└── .github/                  # Issue / PR templates
```

## Partner resources

Structure clearance files, radome design guides, production test guides and the production test tool are NDA-restricted and are **not available from this public repository or public Releases**. NDA partners may request access through the official business channel:

- Business email: **sales@possumic.com**
- Contact form: <https://www.possumic.com/en/contact#ct15>

See [docs/CONFIDENTIAL_RESOURCES_EN.md](docs/CONFIDENTIAL_RESOURCES_EN.md) for details.

## License

[MIT](LICENSE). Third-party tools, PDF documents and firmware images are governed by the notices included in the release package.

---

## 中文

![version](https://img.shields.io/badge/SDK-v2.1.3-blue)
![license](https://img.shields.io/badge/license-MIT-green)
![platform](https://img.shields.io/badge/platform-RS6x%20%7C%20RS7x-lightgrey)
![language](https://img.shields.io/badge/docs-%E4%B8%AD%E6%96%87%20%7C%20English-orange)

正和微芯（Possumic）官方毫米波雷达 SDK 仓库：提供 RS6x / RS7x 系列芯片与模组的软件开发包、文档、工具、固件镜像和版本发布记录。

[English](#english) · [下载最新版 SDK](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) · [CDK 开发环境](docs/CDK_ENVIRONMENT.md) · [快速开始](docs/QUICK_START.md) · [发布说明](Release%20Notes.md) · [发布与版本规范](docs/RELEASING.md)

### 当前版本

| 项目 | 内容 |
| --- | --- |
| SDK 版本 | **V2.1.3** |
| 内部版本标识 | `V2.1.3_R0.0_M0.0.0.0` |
| 发布日期 | 2026-12-11 |
| 完整发布包 | [`RS6x_7x_mmWave_sdk_V2.1.3.zip`](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest/download/RS6x_7x_mmWave_sdk_V2.1.3.zip) |
| 版本说明 | [Release Notes.md](Release%20Notes.md) |
| 校验值 | 见 [SHA256SUMS](metadata/SHA256SUMS) 与 [version.json](metadata/version.json) |

> 完整 SDK 压缩包约 **210 MiB**，包含嵌入式 Python 环境、上位机工具和固件镜像，因此作为 **GitHub Release 资源**发布，而不是直接提交进 Git 历史。这样可以保证 clone 轻量、历史干净，每个版本的文件都能直接下载。

### 支持范围

本 SDK 覆盖以下芯片系列及对应模组/开发板（以发布包内最新数据手册为准）：

| 芯片系列 | 代表模组 | 开发板 / 评估板 | 相关说明 |
| --- | --- | --- | --- |
| RS6130 | MRS6130-P1806、MRS6130-P1812 | MRS6130-AIP-DEV-V1 | 快速入门、硬件设计、数据手册 |
| RS6240 | MRS6240-P2512 | MRS6240-AIP-DEV-V1 | 支持点云处理与评估工具 |
| RS6241 | MRS6241-P2828-M62、MRS6241-P2840-M81 | MRSx241-DEV-V1 | 支持 AB 帧配置与避障示例 |
| RS7241 | MRS7241-P2828-M62、MRS7241-P2840-M81 | MRSx241-DEV-V1 | 支持 AB 帧、避障示例、Linux Host Sample |

完整清单和文档索引见 [docs/SUPPORTED_DEVICES.md](docs/SUPPORTED_DEVICES.md)。

### 快速上手

1. 下载 [最新 Release 压缩包](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest)；
2. 解压到**不含中文和空格**的路径，例如 `D:\Possumic\RS6x_7x_mmWave_sdk_V2.1.3`；
3. 先读 `Software_Kit/01_Document/CN` 或 `EN` 中的 **Evaluation Quick Start Guide**；
4. 安装 `Software_Kit/03_Tool/USB Serial Driver` 下的串口驱动，连接模块；
5. 使用 `RadarDebugTool` 配置参数，使用 `RadarAnalysisTool` 观察点云；
6. 开发代码从 `Software_Kit/02_SDK/psdf_sdk/project` 开始，API 详见 SDK 参考手册。

需要开发环境 IDE？见 [CDK 开发环境](docs/CDK_ENVIRONMENT.md)。详细步骤见 [快速开始](docs/QUICK_START.md)，压缩包目录说明见 [软件包结构](docs/PACKAGE_LAYOUT.md)。

<details>
<summary>校验下载文件是否完整（可选，量产或来源存疑时再做）</summary>

普通用户下载后直接解压使用即可，无需校验。如果下载中途中断、文件来自第三方镜像，或量产环境需要留痕，可比对文件指纹确认与官方发布的一致：

- 官方校验值：[SHA256SUMS](metadata/SHA256SUMS)、[version.json](metadata/version.json)
- Windows PowerShell：`Get-FileHash -Algorithm SHA256 <文件名>`
- Linux / macOS / Git Bash：`sha256sum <文件名>`

把得到的结果与 SHA256SUMS 中的值比对，一致即说明文件完整未被改动。

</details>

### 这个仓库里有什么

```text
.
├── README.md                 # 项目主页（英文优先，含中文）
├── README_EN.md              # 英文单页版
├── Release Notes.md          # 官方发布说明（英中双语，英文优先）
├── LICENSE                   # MIT License
├── metadata/
│   ├── SHA256SUMS            # 发布包校验值
│   └── version.json          # 机器可读的版本元数据
├── docs/
│   ├── QUICK_START.md / QUICK_START_EN.md
│   ├── PACKAGE_LAYOUT.md / PACKAGE_LAYOUT_EN.md
│   ├── SUPPORTED_DEVICES.md / SUPPORTED_DEVICES_EN.md
│   ├── RELEASING.md / RELEASING_EN.md
│   ├── CDK_ENVIRONMENT.md / CDK_ENVIRONMENT_EN.md
│   ├── CODE_OF_CONDUCT.md    # 行为准则（英文优先双语）
│   └── CONFIDENTIAL_RESOURCES.md / CONFIDENTIAL_RESOURCES_EN.md
└── .github/                  # Issue / PR 模板
```

完整 SDK 在 [Releases](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases) 页面下载，包含：

- `Hardware_Kit/`：硬件设计资料、原理图/PCB 指南、模组数据手册；
- `Software_Kit/01_Document/`：中英文 SDK、HIF、雷达算法与工具手册；
- `Software_Kit/02_SDK/psdf_sdk/`：SDK 源码、驱动、示例工程、AI Possumate 工具；
- `Software_Kit/03_Tool/`：烧录工具、调试工具、分析工具、Host Sample、串口驱动；
- `Software_Kit/04_Image/`：各模组、各应用场景的预编译固件镜像。

### 开发环境（CDK）

SDK 中的 `.cdkproj` 工程需要 **C-Sky Development Kit（CDK）V2.24.11** 打开编译。CDK 安装包约 1.58 GB（第三方 IDE），从官方下载页获取后安装，不随 SDK 源码包分发。详见 [docs/CDK_ENVIRONMENT.md](docs/CDK_ENVIRONMENT.md)。

### 版本与更新

版本规则：`vMAJOR.MINOR.PATCH`，与发布包内 `Vx.y.z_R..._M...` 标识对应。标签一经发布不再修改；修复问题请发布新的 patch 版本。详见 [发布与版本规范](docs/RELEASING.md)。

- 新版本发布后，README 顶部版本徽章、`Release Notes.md`、`version.json` 和 `SHA256SUMS` 会同步更新；
- 旧版本 Release 会保留，并在说明中标注是否仍受支持；
- 建议通过 [Releases 页面](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases) 或 Watch → Releases 订阅更新。

### 受限资料（Partner Resources）

结构 clearance 模型、天线罩设计指南、量产测试指南和产测工具属于 NDA 受控资料，**不在公开仓库或公开 Release 中提供下载**。已签署 NDA 的客户/合作伙伴请通过官方商务渠道申请访问权限：

- 商务邮箱：**sales@possumic.com**
- 官网表单：<https://www.possumic.com/en/contact#ct15>

详情见 [docs/CONFIDENTIAL_RESOURCES.md](docs/CONFIDENTIAL_RESOURCES.md)。

### 获取帮助与贡献

- 使用问题、Bug 和文档纠错请提交 [Issue](https://github.com/possumic/RS6x_7x_mmWave_sdk/issues)，并附上 SDK 版本、芯片型号、工具版本、操作系统和日志；
- 文档改进和示例补充欢迎提交 Pull Request；
- 产品资料与技术支持入口：[possumic.com](https://www.possumic.com/)。

### 许可证

本项目采用 [MIT License](LICENSE)。第三方工具、PDF 文档和固件镜像的许可以发布包内各自声明为准。
