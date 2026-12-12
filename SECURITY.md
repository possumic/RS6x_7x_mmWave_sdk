# Security Policy / 安全策略

> Language: **English** · [中文](#中文)

Possumic takes the security of the RS6x_7x mmWave SDK and its associated tools seriously.

## Supported versions

| Version | Status |
| --- | --- |
| V2.1.x | Currently supported; security issues are fixed on this branch first |
| V2.0.x and earlier | No routine security fixes; upgrade to the latest version |

## Reporting a security issue

Do not disclose security vulnerabilities through public Issues, Pull Requests or community channels. Submit them through the official contact methods on [possumic.com](https://www.possumic.com/), with `SECURITY: RS6x_7x mmWave SDK` in the title.

To help us process your report quickly, please include:

- Affected SDK version and tool version;
- Chip / module model;
- Vulnerability type, impact and reproduction steps;
- Possible fix suggestions;
- Your contact information.

We will assess the impact after confirming the issue and publish a note in the fixed release. For user safety, please do not disclose details publicly until a fix is released.

## Archive integrity

Every SDK release includes `SHA256SUMS`. Verify the hash after downloading and avoid archives from unknown sources. See [QUICK_START_EN.md](docs/QUICK_START_EN.md) for verification instructions.

---

## 中文

正和微芯重视 RS6x_7x mmWave SDK 及其配套工具的安全性。

### 支持的版本

| 版本 | 状态 |
| --- | --- |
| V2.1.x | 当前支持，安全问题将优先在此分支修复 |
| V2.0.x 及更早 | 不再提供常规安全修复，建议升级到最新版本 |

### 报告安全问题

请勿通过公开 Issue、Pull Request 或社区频道披露安全漏洞。请通过 [possumic.com](https://www.possumic.com/) 官网提供的官方联系方式提交，并在标题中注明 `SECURITY: RS6x_7x mmWave SDK`。

为提高处理效率，请尽量提供：

- 受影响的 SDK 版本和工具版本；
- 芯片/模组型号；
- 漏洞类型、影响范围和复现步骤；
- 可能的修复建议；
- 你的联系方式。

我们会在确认问题后评估影响，并在修复版本中发布说明。出于用户安全考虑，在修复发布前请暂不公开细节。

### 发布包完整性

每次 SDK 发布都附带 `SHA256SUMS`。下载后请校验哈希值，避免使用来源不明的压缩包。校验方法见 [QUICK_START.md](docs/QUICK_START.md)。
