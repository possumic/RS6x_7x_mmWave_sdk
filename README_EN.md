# RS6x_7x mmWave SDK

![version](https://img.shields.io/badge/SDK-v2.1.3-blue)
![license](https://img.shields.io/badge/license-MIT-green)
![platform](https://img.shields.io/badge/platform-RS6x%20%7C%20RS7x-lightgrey)

> The primary [README.md](README.md) is bilingual with English first. This page is the English-only version.

Official Possumic mmWave radar SDK repository for the RS6x / RS7x SoC family: software packages, documentation, tools, firmware images and release history.

[中文 README](README.md) · [Download latest SDK](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) · [CDK Environment](docs/CDK_ENVIRONMENT_EN.md) · [Quick Start](docs/QUICK_START_EN.md) · [Release Notes](Release%20Notes.md#english) · [Release Policy](docs/RELEASING_EN.md)

## Current release

| Item | Value |
| --- | --- |
| SDK version | **V2.1.3** |
| Internal ID | `V2.1.3_R0.0_M0.0.0.0` |
| Released | 2026-12-11 |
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

## Partner resources

Structure clearance files, radome design guides, production test guides and the production test tool are NDA-restricted and are **not available from this public repository or public Releases**. NDA partners may request access through the official business channel:

- Business email: **sales@possumic.com**
- Contact form: <https://www.possumic.com/en/contact#ct15>

See [docs/CONFIDENTIAL_RESOURCES_EN.md](docs/CONFIDENTIAL_RESOURCES_EN.md) for details.

## License

[MIT](LICENSE). Third-party tools, PDF documents and firmware images are governed by the notices included in the release package.
