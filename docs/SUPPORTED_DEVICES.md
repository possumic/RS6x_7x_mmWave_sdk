# 芯片、模组与开发板支持矩阵

本页根据 V2.1.3 发布包内的文档和固件镜像整理，用于快速确认手上硬件是否在本 SDK 覆盖范围内。最终规格、频段、引脚和天线设计请以 `Hardware_Kit/01_Document/` 和 `Software_Kit/01_Document/` 中的最新 PDF 为准。

## SoC 系列

| SoC | 发布包中的代表模组 | 发布包中的开发/评估板 | 说明 |
| --- | --- | --- | --- |
| RS6130 | MRS6130-P1806、MRS6130-P1812 | MRS6130-AIP-DEV-V1 | 提供数据手册、模组手册、硬件设计与 PCB Layout 指南 |
| RS6240 | MRS6240-P2512 | MRS6240-AIP-DEV-V1 | 提供数据手册、模组手册、硬件设计指南 |
| RS6241 | MRS6241-P2828-M62、MRS6241-P2840-M81 | MRSx241-DEV-V1 | V2.1.3 新增 AB 帧相关支持，提供避障示例 |
| RS7241 | MRS7241-P2828-M62、MRS7241-P2840-M81 | MRSx241-DEV-V1 | V2.1.3 新增 AB 帧与避障示例，提供 Linux HIF Host Sample |

## 发布包中的固件镜像应用

`Software_Kit/04_Image/` 中按应用和模组预编译的镜像包括：

| 应用 | 覆盖的模组示例 |
| --- | --- |
| ObstacleAvoidance（避障） | MRS6240-HS、MRS6241-P2828、MRS7241-P2828-HS |
| Posture（姿态） | MRS6130-P1812、MRS6240-P2512、MRS6241-P2828、MRS7241-P2828-HS |
| ReportDataCube1D | MRS6130-P1806 / P1812、MRS6240-P2512、MRS6241-P2828 / P2840、MRS7241-P2828-HS / P2840-HS |
| ReportDataCube2D | MRS6130-P1806 / P1812、MRS6240-P2512、MRS6241-P2828 / P2840、MRS7241-P2828-HS / P2840-HS |
| Sleep（低功耗） | MRS6130-P1812、MRS6240-P2512、MRS6241-P2828、MRS7241-P2828-HS |
| Tracking（跟踪） | MRS6130-P1806 / P1812、MRS6240-P2512、MRS6241-P2828 / P2840、MRS7241-P2828-HS / P2840-HS |
| Vehicle（车载） | MRS6241-P2840-HS、MRS7241-P2840-HS |
| RadarAnalysis | MRS6130-P1806 / P1812、MRS6240-P2512、MRS6241-P2828、MRS6241-P2840-HS、MRS7241-P2828-HS / P2840-HS |

> 表中“MRS6240-HS”等标识来自镜像文件名中的简写，具体操作前请核对对应模组的规格书和发布说明。

## AB 帧支持（V2.1.3）

- **支持**：MRS624x（含 MRS6241）、MRS724x 系列，默认开启 AB 帧；
- **不支持**：MRS6130、MRS6240；
- 切换 AB 帧时，B 帧的最大速度与速度分辨率会根据 A 帧自动计算默认值；
- AB 帧的 DopplerFFT 配置必须保持一致，B 帧仅可配置最大速度与速度分辨率；
- MRS6130 系列起始频率可配置范围调整为 **58 GHz ~ 63.3 GHz**。

## 版本兼容性与升级

从旧版本升级时请重点检查：

1. `Release Notes.md` 中对应芯片系列的新增、修改和已知问题；
2. 固件镜像文件名中的模组型号与硬件版本是否匹配；
3. RadarDebugTool / RadarAnalysisTool 是否需要升级到 V2.1.3 发布包中的版本；
4. API 变更（如 CAN Driver、GPADC Driver、HIF 扩展头）是否影响现有工程；
5. 产测流程是否受 efuse 与角度校准相关修复影响。

更多背景见 [Release Notes](../Release%20Notes.md) 与 [发布与版本规范](RELEASING.md)。
