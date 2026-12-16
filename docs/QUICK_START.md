# 快速开始

本页帮助你在最短时间内跑通 RS6x / RS7x 毫米波雷达 SDK。不同模组、开发板和应用场景的完整步骤请以 SDK 压缩包内的 PDF 手册为准，本页用于建立正确的操作顺序和文档索引。

## 1. 准备

- Windows PC（当前发布包中的 RadarAnalysisTool、RadarDebugTool 和 BurnTool 为 Windows 程序）；
- 正和微芯毫米波雷达模组或开发板，以及配套的 USB / UART 连接；
- [最新 SDK 压缩包](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest)；
- 建议预留 1 GB 以上磁盘空间（压缩包约 210 MiB，解压后约 365 MiB）。

## 2. 安装 CDK 开发环境

SDK 中的 `.cdkproj` 工程需要 **C-Sky Development Kit（CDK）V2.24.11** 打开编译。CDK 安装包约 1.58 GB，不随 SDK 源码包分发，也不纳入 Git：

- 官网下载页：<https://www.possumic.com/en/download>（查找 CDK / 开发环境条目）；
- 如需直链或离线介质，联系 <sales@possumic.com>。

下载后解压到**不含中文和空格**的路径并运行 `setup.exe` 完成安装。版本信息、安装步骤和常见问题详见 [CDK_ENVIRONMENT.md](CDK_ENVIRONMENT.md)。

## 3. 下载 SDK

打开 [Releases 页面](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest)，下载 `RS6x_7x_mmWave_sdk_V2.1.3.zip`。

## 4. 解压

解压到**不含中文、空格和特殊字符**的路径，例如：

```text
D:\Possumic\RS6x_7x_mmWave_sdk_V2.1.3
```

如果解压后中文文件名出现乱码，建议使用 7-Zip 等支持 GBK 文件名的解压工具重新解压。目录说明见 [PACKAGE_LAYOUT.md](PACKAGE_LAYOUT.md)。

## 5. 先读这份文档

根据目标选择入门手册（都在 `Software_Kit/01_Document/` 下）：

| 目标 | 中文文档 | English document |
| --- | --- | --- |
| 评估模组 / 快速看到点云 | `CN/RS6x_7x_毫米波雷达评估_快速入门_V1.6.pdf` | `EN/RS6x_7x_mmWave_Radar_Evaluation_Quick_Start_Guide_V1.6.pdf` |
| 开始软件开发 | `CN/RS6x_7x_毫米波雷达开发_快速入门_V1.5.pdf` | `EN/RS6x_7x_mmWave_Radar_Development_Quick_Start_Guide_V1.5.pdf` |
| HIF 通信开发 | `CN/RS6x_7x_HIF开发_快速入门_V1.2.pdf` | `EN/RS6x_7x_HIF_Development_Quick_Start_Guide_V1.2.pdf` |
| API 参考 | `CN/RS6x_7x_SDK_参考手册_V1.4.pdf` | `EN/RS6x_7x_SDK_Reference_Manual_V1.4.pdf` |
| 点云数据处理 | `CN/RS6x_7x_毫米波雷达_点云流程_参考手册_V1.3.pdf` | `EN/RS6x_7x_mmWave_Radar_Point_Cloud_Processing_Reference_Manual_V1.3.pdf` |

## 6. 连接硬件

1. 根据开发板/模组资料正确供电并连接 UART / SPI 等接口；接线定义见 `Hardware_Kit/01_Document/` 中的硬件设计和模组手册。
2. 安装串口驱动：

   - 双串口板卡：`Software_Kit/03_Tool/USB Serial Driver/CH343SER for dual uart.ZIP`
   - UART / SPI / I2C 转换器：`Software_Kit/03_Tool/USB Serial Driver/ch347driver for uart spi_i2c.zip`

3. 在设备管理器中确认分配的 COM 口。

## 7. 配置与观察

1. 解压并运行 `Software_Kit/03_Tool/RadarDebugTool/RadarDebugTool_V1.0.2.4.7z` 中的调试工具，选择对应平台（RS6130 / RS6240 / RS6241 / RS7241）和串口；
2. 加载目标应用对应的参数配置，下发并开始检测；
3. 解压并运行 `Software_Kit/03_Tool/RadarAnalysisTool/` 中对应语言的分析工具查看点云和目标输出；
4. 若帧周期设置过小导致“数据长度不完整”，请增大帧周期（见 [Release Notes](../Release_Notes.md) 已知问题）。

## 8. 开发与烧录

- SDK 源码入口：`Software_Kit/02_SDK/psdf_sdk/`，主要子目录为 `project`、`platform`、`kernel`、`libs`、`subsys`、`ai_possumate`；
- 示例工程：`psdf_sdk/project/` 下的 `basic`、`driver`、`hello_word`、`mmwave`、`subsys`；
- 编译环境、工程结构和 API 说明：`RS6x_7x_SDK_参考手册_V1.4.pdf`；
- 固件烧录：使用 `Software_Kit/03_Tool/BurnTool/BurnTool_V1.1.1.2.7z` 与 `DownloadLib`，详细流程见 `RS6x_7x_固件下载_开发手册_V1.10.pdf`；
- 预编译镜像：`Software_Kit/04_Image/`，命名格式为 `<应用>_<模组>_<版本>.img`，例如 `ObstacleAvoidance_mrs6241_p2840_hs.img`。

## 9. 主机接入示例

`Software_Kit/03_Tool/HostSample/` 提供：

- `ESP32S3_HostDriver_c.zip`：ESP32-S3 C 语言主机示例；
- `Linux_HostDriver_c.zip`：Linux C 主机示例；
- `Linux_HostDriver_python.zip`：Linux Python 主机示例。

HIF 协议细节见 `RS6x_7x_HIF_参考手册_V1.3.pdf`。

## 遇到问题？

提交 Issue 并附上：

- SDK 版本和内部版本标识；
- 芯片型号、模组型号、开发板版本；
- 使用的工具及版本、操作系统；
- 完整日志、参数配置和最小复现步骤。
