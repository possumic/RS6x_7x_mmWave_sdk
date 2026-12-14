# 贡献指南

感谢你帮助改进 RS6x_7x mmWave SDK 的文档和使用体验。

本仓库目前以**文档、版本元数据和支持信息**为主。SDK 源码、工具和固件镜像随 GitHub Release 发布，源码类变更由正和微芯内部评审后统一发布；社区贡献优先接收文档纠错、使用示例、FAQ 和问题报告。

## 提交 Issue

提交前请先搜索已有 Issue。建议包含：

- SDK 版本（从 `version.json` 或 Release 页面确认）；
- 芯片型号、模组型号、开发板版本；
- 使用的工具及版本（RadarDebugTool / RadarAnalysisTool / BurnTool 等）；
- 操作系统、编译器和主机环境；
- 完整日志、截图、参数配置和最小复现步骤；
- 期望行为与实际行为。

安全漏洞请勿使用公开 Issue，参见 [SECURITY.md](SECURITY.md)。

## 提交 Pull Request

适合 PR 的内容：

- README / docs 中的错别字、失效链接、过时信息；
- 补充常见问题的解决方法；
- 增加清晰的示例命令或配置说明；
- 改进中英文文档的一致性。

提交步骤：

1. Fork 本仓库并创建分支，例如 `docs/fix-quick-start-link`；
2. 修改内容时保持 Markdown 结构清晰，中英文文档尽量同步；
3. 如果涉及版本信息，请同步更新 `version.json`、`Release Notes.md` 和 README；
4. 在 PR 中说明动机、改动范围和验证方式；
5. 等待维护者评审。

## 行为准则

请保持友善、专业和尊重。见 [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md)。

## 技术支持

产品资料与商务/技术支持入口：[possumic.com](https://www.possumic.com/)。
