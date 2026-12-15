# 发布与版本规范

本文定义 RS6x_7x mmWave SDK 的版本命名、分支策略和发布流程。目标是：用户始终能找到最新稳定版本，升级时可验证、可回溯，旧版本不会被悄悄覆盖。

## 1. 版本命名

| 场景 | 格式 | 示例 |
| --- | --- | --- |
| 对外 SDK 版本 | `Vx.y.z` | `V2.1.3` |
| 发布包内部标识 | `Vx.y.z_R..._M...` | `V2.1.3_R0.0_M0.0.0.0` |
| Git 标签 / Release tag | `vx.y.z` | `v2.1.3` |
| 预发布版本 | `vx.y.z-rc.n` | `v2.2.0-rc.1` |
| 压缩包文件名 | `RS6x_7x_mmWave_sdk_Vx.y.z.zip` | `RS6x_7x_mmWave_sdk_V2.1.3.zip` |

规则：

- `MAJOR`：不兼容的 API、平台或工程结构变化；
- `MINOR`：新增功能、新增芯片/模组支持，保持向后兼容；
- `PATCH`：问题修复、文档修正、工具小版本更新；
- 标签一旦发布不得修改或删除；需要更正时发布新的 `PATCH` 版本；
- `main` 分支始终指向当前稳定文档和最新版本的元数据。

## 2. 仓库与发布包的分工

- **Git 仓库**：README、Release Notes（含变更摘要）、版本元数据、文档、Issue/PR 模板；
- **GitHub Release**：完整 SDK 压缩包、校验文件、版本说明和下载链接。

不要把大于 100 MB 的二进制文件直接提交进 Git；不要删除或覆盖旧 Release。这样仓库体积不会随版本数量线性增长。

## 3. 发布前检查清单

1. 确认变更类型（MAJOR / MINOR / PATCH），确定版本号；
2. 整理 `Release_Notes.md`，至少包含：新增功能、性能改进、问题修复、文档更新、工具更新、已知问题；
3. 更新 `Release_Notes.md`，用中文/英文简要列出对应用户的变化；
4. 更新 `version.json`：`version`、`internal_version`、`release_tag`、`released_at`、`asset.sha256`、`asset.size_bytes`；
5. 更新 `metadata/SHA256SUMS`、README 顶部版本徽章和版本表格；
6. 更新 [SUPPORTED_DEVICES.md](SUPPORTED_DEVICES.md)，如新增芯片、模组或镜像应用；
7. 更新 [PACKAGE_LAYOUT.md](PACKAGE_LAYOUT.md)，如目录结构发生变化；
8. 在干净的目录中打包，顶层文件夹命名为 `RS6x_7x_mmWave_sdk_Vx.y.z`；
9. 生成校验值并与发布包一起上传：

   ```powershell
   Get-FileHash -Algorithm SHA256 .\RS6x_7x_mmWave_sdk_Vx.y.z.zip
   ```

10. 确认压缩包可在 Windows 下正常解压，中文文件名无异常，关键 PDF 与 `.img` 文件存在。

## 4. 发布步骤

```bash
# 1. 提交文档与版本元数据
git add .
git commit -m "release: vX.Y.Z"
git push origin main

# 2. 创建不可变标签
git tag -a vX.Y.Z -m "RS6x_7x mmWave SDK vX.Y.Z"
git push origin vX.Y.Z
```

然后在 GitHub 网页端或 API 创建 Release：

- Tag：`vX.Y.Z`；
- Title：`RS6x_7x mmWave SDK vX.Y.Z`；
- Body：粘贴 `Release_Notes.md` 对应版本内容，并附 `metadata/SHA256SUMS` 中的校验值；
- Assets：上传 `RS6x_7x_mmWave_sdk_Vx.y.z.zip` 和 `metadata/SHA256SUMS`；
- 稳定版勾选 **Set as a latest release**；预发布版勾选 **Set as a pre-release**；
- 发布后用无痕窗口验证下载链接和校验值。

## 5. V2.1.3 发布记录

| 项目 | 值 |
| --- | --- |
| 对外版本 | V2.1.3 |
| 标签 | `v2.1.3` |
| 发布包 | `RS6x_7x_mmWave_sdk_V2.1.3.zip` |
| 大小 | 220,096,732 字节 |
| SHA-256 | `029fed3f11e53eb12d3fcceeb063c0c43b35f5defa5527a56d73630bb894e276` |

历史说明：该发布包最初创建时使用了通用标签 `SDK`。为便于后续版本管理，建议将稳定版本统一迁移到语义化标签 `v2.1.3`，后续版本依次使用 `v2.1.4`、`v2.2.0` 等。`releases/latest` 链接不受标签命名变化影响，建议用户优先使用。

## 6. 旧版本处理

- 旧 Release 保留下载，不删除；
- 在旧 Release 顶部添加“Deprecated / 已过时”说明，并指向推荐版本；
- 至少保留最近两个 MINOR 版本的安全修复；
- 若存在破坏性变更，在 `Release_Notes.md` 和 Release Body 中写明迁移步骤。

## 7. 通知用户

每次正式发布后：

1. 在组织 `community` 仓库或官网下载页同步版本信息；
2. 通过 GitHub Watch → Releases 通知订阅者；
3. 将本仓库 README 中的“当前版本”更新为新版本；
4. 记录本次发布涉及的芯片系列，便于支持团队快速回答兼容性问题。
