# RS6x_7x mmWave SDK

![version](https://img.shields.io/badge/SDK-v2.1.3-blue)
![license](https://img.shields.io/badge/license-MIT-green)
![platform](https://img.shields.io/badge/platform-RS6x%20%7C%20RS7x-lightgrey)

Official Possumic mmWave radar SDK repository for the RS6x / RS7x SoC family: software packages, documentation, tools, firmware images and release history.

[中文 README](README.md) · [Download latest SDK](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) · [CDK Environment](docs/CDK_ENVIRONMENT.md) · [Quick Start](docs/QUICK_START.md) · [Changelog](CHANGELOG.md) · [Release Policy](docs/RELEASING.md)

## Current release

| Item | Value |
| --- | --- |
| SDK version | **V2.1.3** |
| Internal ID | `V2.1.3_R0.0_M0.0.0.0` |
| Released | 2026-12-11 |
| Full package | [`RS6x_7x_mmWave_sdk_V2.1.3.zip`](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest/download/RS6x_7x_mmWave_sdk_V2.1.3.zip) |
| Release notes | [Release Notes.md](Release%20Notes.md) · [CHANGELOG.md](CHANGELOG.md) |
| Checksum | [SHA256SUMS](SHA256SUMS) · [version.json](version.json) |

The full SDK archive is distributed as a [GitHub Release](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) asset because it contains an embedded Python environment, desktop tools and firmware images. This keeps Git clones small and release downloads verifiable.

## Get started

1. Download the latest release archive.
2. Verify it with [SHA256SUMS](SHA256SUMS).
3. Extract it to a path without non-ASCII characters or spaces.
4. Read the Evaluation Quick Start Guide in `Software_Kit/01_Document/EN`.
5. Install the USB serial driver from `Software_Kit/03_Tool/USB Serial Driver`.
6. Configure the radar with RadarDebugTool and visualize points with RadarAnalysisTool.
7. Start development from `Software_Kit/02_SDK/psdf_sdk/project`.

To build the `.cdkproj` projects, install **C-Sky Development Kit (CDK) V2.24.11**. The ~1.58 GB installer is a third-party IDE distributed from the [official download page](https://www.possumic.com/en/download), not bundled with the SDK source package. See [docs/CDK_ENVIRONMENT.md](docs/CDK_ENVIRONMENT.md).

See [Quick Start](docs/QUICK_START.md) and [Package Layout](docs/PACKAGE_LAYOUT.md) for details.

## Repository guide

- [Supported devices](docs/SUPPORTED_DEVICES.md)
- [CDK development environment](docs/CDK_ENVIRONMENT.md)
- [Release and versioning policy](docs/RELEASING.md)
- [Contributing](CONTRIBUTING.md)
- [Security policy](SECURITY.md)
- [Product portal](https://www.possumic.com/en/product)

## Partner resources

Structure clearance files, radome design guides, production test guides and the production test tool are NDA-restricted and are **not available from this public repository or public Releases**. NDA partners may request access through the official business channel:

- Business email: **sales@possumic.com**
- Contact form: <https://www.possumic.com/en/contact#ct15>

See [docs/CONFIDENTIAL_RESOURCES.md](docs/CONFIDENTIAL_RESOURCES.md) for details.

## License

[MIT](LICENSE). Third-party tools, PDF documents and firmware images are governed by the notices included in the release package.
