# SDK 压缩包目录说明

仓库 [`sdk/V2.1.3/`](../sdk/V2.1.3/) 中提供了 V2.1.3 发布包的解压快照，也可以从 [最新 Release](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) 下载 ZIP 后自行解压。你会看到如下结构：

```text
RS6x_7x_mmWave_sdk_V2.1.3/
├── Hardware_Kit/
│   └── 01_Document/
│       ├── CN/                      # 中文硬件资料
│       └── EN/                      # English hardware documents
├── Software_Kit/
│   ├── 01_Document/
│   │   ├── CN/                      # 中文 SDK / 算法 / 工具手册
│   │   └── EN/                      # English SDK / algorithm / tool guides
│   ├── 02_SDK/
│   │   └── psdf_sdk/
│   │       ├── project/             # 示例与工程
│   │       ├── platform/            # 平台与芯片相关代码
│   │       ├── kernel/              # 内核相关代码
│   │       ├── libs/                # 库文件
│   │       ├── subsys/              # 子系统
│   │       ├── ai_possumate/        # AI Possumate 工具链
│   │       └── tools/               # 内置 Python 环境与脚本工具
│   ├── 03_Tool/
│   │   ├── BurnTool/                # 烧录工具
│   │   ├── DownloadLib/             # 下载库
│   │   ├── RadarDebugTool/          # 雷达调试与参数配置
│   │   ├── RadarAnalysisTool/       # 点云与目标数据分析
│   │   ├── HifMsgDataCollectionLib/ # HIF 数据采集库
│   │   ├── HostSample/              # MCU / Linux 主机示例
│   │   └── USB Serial Driver/       # 串口驱动
│   └── 04_Image/                    # 预编译固件镜像
├── Release_Notes.txt                # 官方原始发布说明
└── filelist.txt                     # 发布包目录清单
```

## 各部分如何使用

| 目录 | 用途 | 典型操作 |
| --- | --- | --- |
| `Hardware_Kit/01_Document` | 芯片数据手册、硬件设计指南、PCB Layout 指南、模组规格书、开发板用户指南 | 硬件设计前必读；确认供电、接口和天线布局 |
| `Software_Kit/01_Document` | SDK 参考手册、HIF 手册、快速入门、点云处理手册、工具手册 | 开发前按 [QUICK_START.md](QUICK_START.md) 的索引阅读 |
| `Software_Kit/02_SDK/psdf_sdk` | SDK 源码和示例工程 | 从 `project/` 开始，结合 SDK 参考手册编译和调试 |
| `Software_Kit/03_Tool` | 烧录、调试、分析、主机示例和驱动 | 先装驱动，再调试参数，最后烧录固件 |
| `Software_Kit/04_Image` | 各平台/应用的预编译 `.img` 固件 | 用 BurnTool 烧录；文件名标识应用与模组 |
| `Release_Notes.txt` | 官方完整版本说明（中英文） | 升级前逐项核对新增、修复和已知问题 |

## 固件镜像命名

`Software_Kit/04_Image/` 中的文件通常形如：

```text
<应用>_<模组>_<版本标识>.img
```

例如：

- `ObstacleAvoidance_mrs6241_p2840_hs.img`
- `Posture_mrs6130_p1812.img`
- `ReportDataCube1D_mrs7241_p2840_hs.img`
- `Tracking_mrs6240_p2512.img`

其中 `hs` 等后缀表示特定配置变体，请以对应模组文档和发布说明为准。

## 关于文件名编码

发布包中的部分中文文件名采用 GBK 编码。某些解压工具在 Windows 上可能显示为乱码。若出现乱码，建议使用 7-Zip 重新解压，或优先使用同目录下的英文版文档。

## 为什么完整 SDK 不放在 Git 仓库里

- 压缩包 220 MB、解压后 365 MB、超过 6000 个文件，其中大部分是嵌入式 Python 运行时和工具；
- 直接提交会让每次 clone 和历史记录都非常沉重，版本升级时仓库体积持续膨胀；
- GitHub Release 原生支持大文件、下载统计、版本说明和永久下载链接，更适合分发 SDK。

仓库内 `sdk/V2.1.3/` 是可浏览的解压快照，方便检索源码、文档与工具配置；[GitHub Release](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) 仍提供官方 ZIP、校验值与下载统计，适合快速获取完整发布包。后续发布流程见 [RELEASING.md](RELEASING.md)。
