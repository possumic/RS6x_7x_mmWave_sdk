# CDK 开发环境（C-Sky Development Kit）

> 编译和调试本 SDK 中的工程需要 CDK IDE。SDK 包内 `Software_Kit/02_SDK/psdf_sdk/project`
> 下的 `.cdkproj` 工程即用 CDK 打开。本页说明版本、获取方式与安装步骤。

## 版本信息

| 项目 | 内容 |
| --- | --- |
| 名称 | C-Sky Development Kit（CDK） |
| 版本 | **V2.24.11**（构建标识 `20250612-1933`） |
| 适用平台 | Windows（InstallShield 安装包 `setup.exe`） |
| 配套 SDK | RS6x_7x mmWave SDK V2.1.3（本仓库） |
| 文件名 | `cdk-windows-V2.24.11-20250612-1933.zip` |
| 文件大小 | 1,656,719,000 字节（约 **1.54 GiB / 1.58 GB**） |

## 获取方式

CDK 安装包体积较大（约 1.58 GB），**不随 SDK 源码包分发，也不纳入 Git 历史**。
请从官方下载页获取：

- 官网下载页：<https://www.possumic.com/en/download>（在列表中查找 CDK / 开发环境条目）
- 如需直链或离线介质，请联系：<sales@possumic.com>

> 维护者注意：若在官网 OSS 上架后有稳定直链，可将上面的下载页链接替换为
> `https://zhenghewx.oss-cn-guangzhou.aliyuncs.com/...` 形式的直链，并保持本页 SHA-256 与线上文件一致。

## 安装步骤

1. 从官网下载页获取安装包；
2. 解压到**不含中文和空格**的路径，例如 `D:\Possumic\CDK\`；
3. 进入解压目录，运行 `setup.exe`，按向导完成安装（安装包内含 gnupg、7-Zip、md5deep 等辅助工具）；
4. 安装完成后启动 CDK，通过 `File → Open` 打开 SDK 中的
   `Software_Kit/02_SDK/psdf_sdk/project` 下的 `.cdkproj` 工程；
5. 编译、下载与调试方法参见 SDK 包内的《RS6x_7x SDK 参考手册》和各芯片的快速入门指南。

## 常见问题

| 问题 | 处理 |
| --- | --- |
| 打开工程提示路径错误 | 将 SDK 与 CDK 都放在不含中文、不含空格的路径下 |
| 安装被安全软件拦截 | 安装包内含 `gpg.exe`、`7za.exe`、`md5deep.exe` 等签名/校验工具，来自 CDK 官方发行包，可确认签名后放行 |
| 下载的版本与 SDK 不匹配 | 使用本页标注的 V2.24.11；配套关系变化时会在本页和 Release Notes 同步说明 |
| 找不到对应的 `.cdkproj` | 确认解压的是完整 SDK 包（`Software_Kit/02_SDK/psdf_sdk/project` 目录存在） |

## 第三方声明

CDK 由 **C-Sky** 提供（安装包元数据：`CompanyName=C-Sky`，`CompanyURL=https://www.xrvvm.cn/`），
属于第三方集成开发环境，并非正和微芯自研软件。其安装与使用须遵守 C-Sky 相应的许可协议；
正和微芯仅提供与 RS6x/RS7x SDK 配套的获取与版本指引。SDK 本身的许可见仓库根目录 [LICENSE](../LICENSE)。

<details>
<summary>校验安装包是否完整（可选，量产或来源存疑时再做）</summary>

正常从官网下载后直接安装即可，无需校验。如果下载中途中断、文件来自第三方，或量产环境需要留痕，可比对文件指纹确认与官方一致：

- 官方 SHA-256：`1da2d1d2e46547dc5ff332c395cef61f8adb64f8a3df04028cd95f1c24be585f`
- Windows PowerShell：`Get-FileHash -Algorithm SHA256 .\cdk-windows-V2.24.11-20250612-1933.zip`
- Linux / macOS / Git Bash：`sha256sum cdk-windows-V2.24.11-20250612-1933.zip`

结果一致即说明文件完整未被改动。

</details>
