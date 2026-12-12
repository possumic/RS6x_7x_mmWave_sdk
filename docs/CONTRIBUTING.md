# Contributing / 贡献指南

> Language: **English** · [中文](#中文)

Thank you for helping improve the RS6x_7x mmWave SDK.

This repository tracks documentation, version metadata and an unpacked SDK snapshot under [`sdk/V2.1.3/`](../sdk/V2.1.3/); the official ZIP archive is distributed through [GitHub Releases](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases). See [PACKAGE_LAYOUT_EN.md](PACKAGE_LAYOUT_EN.md) for details. Source code, tools and firmware images are released as binary packages, and source-level changes are reviewed internally by Possumic before release. Community contributions focus on documentation, examples and issue reports.

## Reporting an issue

Search existing issues before filing a new one. Include:

- SDK version (from `version.json` or the Release tag);
- Chip model, module model and development board version;
- Tools and versions used, and the operating system;
- Full logs, parameter configuration and minimal reproduction steps;
- Expected behavior versus actual behavior.

Do not disclose security vulnerabilities through public Issues. See [SECURITY.md](SECURITY.md).

## Submitting a pull request

Good candidates for a PR:

- Typos, broken links and outdated information in the README / docs;
- Solutions to common problems;
- Clear example commands or configuration notes;
- Improving consistency between Chinese and English documentation.

Steps:

1. Fork the repository and create a branch, for example `docs/fix-quick-start-link`;
2. Keep the Markdown structure clear, and update the Chinese and English versions together where applicable;
3. If version information is involved, update `version.json`, `CHANGELOG.md` and the README accordingly;
4. Describe the motivation, scope of changes and how you verified them in the PR;
5. Wait for maintainer review.

## Code of conduct

Please be friendly, professional and respectful. See [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).

## Technical support

Product information and business/technical support: [possumic.com](https://www.possumic.com/).

---

## 中文

感谢你帮助改进 RS6x_7x mmWave SDK 的文档和使用体验。

本仓库以**文档、版本元数据和支持信息**为主，并在 [`sdk/V2.1.3/`](../sdk/V2.1.3/) 提供解压后的 SDK 快照；官方 ZIP 发布包随 GitHub Release 发布。源码类变更由正和微芯内部评审后统一发布，社区贡献优先接收文档纠错、使用示例、FAQ 和问题报告。

### 提交 Issue

提交前请先搜索已有 Issue。建议包含：

- SDK 版本（从 `version.json` 或 Release 页面确认）；
- 芯片型号、模组型号、开发板版本；
- 使用的工具及版本（RadarDebugTool / RadarAnalysisTool / BurnTool 等）；
- 操作系统、编译器和主机环境；
- 完整日志、截图、参数配置和最小复现步骤；
- 期望行为与实际行为。

安全漏洞请勿使用公开 Issue，参见 [SECURITY.md](SECURITY.md)。

### 提交 Pull Request

适合 PR 的内容：

- README / docs 中的错别字、失效链接、过时信息；
- 补充常见问题的解决方法；
- 增加清晰的示例命令或配置说明；
- 改进中英文文档的一致性。

提交步骤：

1. Fork 本仓库并创建分支，例如 `docs/fix-quick-start-link`；
2. 修改内容时保持 Markdown 结构清晰，中英文文档尽量同步；
3. 如果涉及版本信息，请同步更新 `version.json`、`CHANGELOG.md` 和 README；
4. 在 PR 中说明动机、改动范围和验证方式；
5. 等待维护者评审。

### 行为准则

请保持友善、专业和尊重。见 [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md)。

### 技术支持

产品资料与商务/技术支持入口：[possumic.com](https://www.possumic.com/)。
