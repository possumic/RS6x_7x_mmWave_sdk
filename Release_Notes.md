# Release Notes

> Language: **English** · [中文](#版本说明)

> This file preserves the official original release notes, reorganized by version and category with change summaries. Project home: [Readme.md](Readme.md).

> **NDA-restricted resources**: Names such as the production test guide and production test tool appear only to describe version changes. These files are under NDA and are **not distributed in the public SDK package**. Request access via [docs/CONFIDENTIAL_RESOURCES_EN.md](docs/CONFIDENTIAL_RESOURCES_EN.md).

## Version information

| Item | Value |
| --- | --- |
| SDK version | **V2.1.3** |
| Internal ID | `V2.1.3_R0.0_M0.0.0.0` |
| Released | 2026-11-26 |
| Package | [`RS6x_7x_mmWave_sdk_V2.1.3.zip`](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest/download/RS6x_7x_mmWave_sdk_V2.1.3.zip) |
| SHA-256 | `acc38a7f3a1d020565766fe50094763db1f9421401010ebcf7f8004150b8720e` |
| Release policy | [docs/RELEASING_EN.md](docs/RELEASING_EN.md) |

---

<a id="english"></a>

# English

## Features

- Added the AI_Possumate tool, supporting AI Agent access for fully automated development;
- RS624x / RS7241 added the ObstacleAvoidance Sample radar application scenario for robotics obstacle avoidance, UAV and other applications;
- Added CAN Driver;
- Added HIF extended header function to improve single-frame message throughput;
- Added IO-Wake-up function;
- Added OTA function;
- Added elevation and azimuth filtering function;
- Added GPADC Driver;
- Added Linux HIF Host Sample;
- Firmware supports adaptive bandwidth calibration, optimizes radar noise floor and reduces spurious points;
- Firmware supports adaptive gain + DRR, improving target power dynamic range;
- Firmware supports high-speed mobile platforms and velocity ambiguity resolution, with a maximum target speed of ±200 km/h.

## Performance

- Optimized radar startup calibration time to less than 100 ms.

## Fixes

- Fixed incorrect DCXO ITrim register configuration;
- Fixed efuse read/write logic, parameter passing and verification errors;
- Fixed sign flipping of calibration data during production-test angle calibration;
- Fixed an issue on MRS6241_P2840_M81 / MRS7241_P2840 where excessively high RF gain during production-test performance testing caused cube saturation and affected noise floor data.

## Documentation

### Added

| No. | Document |
| --- | --- |
| 1 | 《MRS7241-P2840-M81_mmWave_Radar_Module_Datasheet_Vx.x.pdf》 |
| 2 | 《RS7241_Hardware_Design_and_PCB_Layout_Guide_Vx.x.pdf》 |
| 3 | 《MRS7241-P2840-M81_毫米波雷达模组_规格书_Vxxx.pdf》 |
| 4 | 《RS7241_Datasheet_Vx.x_EN.pdf》 |
| 5 | 《RS7241_硬件设计和PCB Layout_指导手册_Vxxx.pdf》 |
| 6 | 《MRS6130-AIP-DEV-V1_mmWare_Radar_Development_Board_User_Guide_Vx.x.pdf》 |
| 7 | 《MRS6240-AIP-DEV-V1_mmWave_Radar_Developmemt_Board_User_Guide_Vx.x.pdf》 |
| 8 | 《RS6x_7x_Key_BOM_Selection_Guide_Vx.x.pdf》 |
| 9 | 《RS6240_Hardware_Design_And_PCB_Layout_Guidelines_Vx.x.pdf》 |
| 10 | 《RS6x_7x_AI_Possumate_Toolkit_User_Guide_EN_Vxxx.pdf》 |
| 11 | 《RS6x_7x_AI_Possumate_Toolkit_使用指南_Vxxx.pdf》 |

### Updated

| No. | Document |
| --- | --- |
| 1 | 《MRS6240-P2512_毫米波雷达模组_规格书_Vxxx.pdf》 |
| 2 | 《MRS6240-P2512_mmWave_Radar_Module_User_Guide_Vx.x.pdf》 |
| 3 | 《RS6x_7x_RadarAnalysisTool_使用手册_Vxxx.pdf》 |
| 4 | 《RS6x_7x_RadarDebugTool_使用手册_Vxxx.pdf》 |
| 5 | 《RS6x_7x_SDK_参考手册_Vxxx.pdf》 |
| 6 | 《RS6x_7x_毫米波雷达_Sample_参考手册_Vxxx.pdf》 |
| 7 | 《RS6x_7x_毫米波雷达_参考手册_Vxxx.pdf》 |
| 8 | 《RS6x_7x_毫米波雷达_点云流程_参考手册_Vxxx.pdf》 |
| 9 | 《RS6x_7x_毫米波雷达开发_快速入门_Vxxx.pdf》 |
| 10 | 《RS6x_7x_毫米波雷达评估_快速入门_Vxxx.pdf》 |
| 11 | 《RS6x_7x_mmWave_Radar_Development_Quick_Start_Guide_Vxxx.pdf》 |
| 12 | 《RS6x_7x_mmWave_Radar_Evaluation_Quick_Start_Guide_Vxxx.pdf》 |
| 13 | 《RS6x_7x_mmWave_Radar_Point_Cloud_Processing_Reference_Manual_Vxxx.pdf》 |
| 14 | 《RS6x_7x_mmWave_Radar_Reference_Manual_Vxxx.pdf》 |
| 15 | 《RS6x_7x_mmWave_Radar_Sample_Reference_Manual_Vxxx.pdf》 |
| 16 | 《RS6x_7x_RadarAnalysisTool_User_Guide_Vxxx.pdf》 |
| 17 | 《RS6x_7x_RadarDebugTool_User_Guide_Vxxx.pdf》 |
| 18 | 《RS6x_7x_SDK_Reference_Manual_Vxxx.pdf》 |
| 19 | 《RS6X_7X_HIF_参考手册_Vx.x.pdf》 |
| 20 | 《RS6x_7x_HIF_Development_Quick_Start_Guide_Vx.x.pdf》 |
| 21 | 《RS6x_7x_HIF_Reference_Manual_Vx.x.pdf》 |
| 22 | 《RS6x_7x_关键BOM选型_指导手册_Vxxx.pdf》 |
| 23 | 《RS6xxx_量产测试_指导手册_Vxxx.pdf》 |
| 24 | 《RS6130_Datasheet_Vxxx_EN.pdf》 |
| 25 | 《RS6130_硬件设计和PCB Layout_指导手册_Vxxx.pdf》 |
| 26 | 《RS6240_Datasheet_Vx.x_EN.pdf》 |
| 27 | 《RS6240_硬件设计和PCB Layout_指导手册_Vxxx.pdf》 |
| 28 | 《RS6241_Datasheet_Vx.x_EN .pdf》 |
| 29 | 《RS6241_硬件设计和PCB Layout_指导手册_Vxxx.pdf》 |
| 30 | 《RS6241_Hardware_Design_and_PCB_Layout_Guide_Vx.x.pdf》 |
| 31 | 《RS6xxx_Production_Testing_Guide_Vx.x.pdf》 |

> Items 23 and 31 are NDA-restricted. Their names are listed only to describe version changes; request access through the business channel.

## Tools

### BurnTool and DownloadLib

- Fixed the issue where, when the radar enters upgrade mode by calling the SDK API, the reset command sent to BROM by BurnTool does not take effect.

### RadarDebugTool

- Added support for the 7241 platform;
- The UI supports two configuration modes. In high-speed detection mode, AB frame information can be configured. After the maximum target speed is entered, the software calculates it automatically; the B frame follows the A frame configuration with no manual configuration required.

### ProductTestingAnalysisTool

- Added support for the 7241 platform.

### RadarAnalysisTool

- Added AB frame function for MRS624x and MRS724x series modules;
- Changed the configurable start frequency range of MRS6130 series modules to 58–63.3 GHz;
- AB frame configuration: when switching AB frames, the maximum measurement speed and resolution of the B frame are calculated from the A frame by default. The DopplerFFT settings of the AB frames must remain consistent; only maximum speed and speed resolution can be configured for the B frame;
- MRS6130 and MRS6240 do not support AB frames. MRS6241 and MRS7241 support AB frame configuration, which is enabled by default.

## Known Issues

- Too-small frame period in RadarAnalysisTool can cause "incomplete data length"; increase the frame period;
- The function `pmu_tmr_init` is not multi-core safe;
- In the HostDriver application layer, if the last data packet of a frame is lost, the whole frame is lost.

---

# 版本说明

> 语言：[English](#english) · **中文**

> 本文件保留官方原始发布说明，按版本与类别重新排版，含各版本变更摘要。项目主页见 [Readme.md](Readme.md)。

> **关于受限资料**：文中出现的量产测试指南、产测工具等名称仅用于说明版本变更。这些文件属于 NDA 受控资料，**不随公开 SDK 包分发**，申请方式见 [docs/CONFIDENTIAL_RESOURCES.md](docs/CONFIDENTIAL_RESOURCES.md)。

## 版本信息

| 项目 | 内容 |
| --- | --- |
| SDK 版本 | **V2.1.3** |
| 内部版本标识 | `V2.1.3_R0.0_M0.0.0.0` |
| 发布日期 | 2026-11-26 |
| 发布包 | [`RS6x_7x_mmWave_sdk_V2.1.3.zip`](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest/download/RS6x_7x_mmWave_sdk_V2.1.3.zip) |
| SHA-256 | `acc38a7f3a1d020565766fe50094763db1f9421401010ebcf7f8004150b8720e` |
| 版本规范 | [docs/RELEASING.md](docs/RELEASING.md) |

---

<a id="中文说明"></a>

# 中文说明

## 新增功能

- 增加 AI_Possumate 工具，支持 AI Agent 接入全自动开发；
- RS624x / RS7241 增加雷达应用场景 ObstacleAvoidance Sample，支持机器人避障、无人机等应用；
- 增加 CAN Driver；
- 增加 HIF 扩展头功能，以提升单帧报文的吞吐量；
- 增加 IO-Wake-up 功能；
- 增加 OTA 功能；
- 增加俯仰角和方位角过滤功能；
- 增加 GPADC Driver；
- 增加 Linux HIF Host Sample；
- 固件支持自适应带宽校正，优化雷达底噪，减少杂点；
- 固件支持自适应增益 + DRR，提升目标功率动态范围；
- 固件支持高速移动平台，支持速度解模糊，最大目标速度支持 ±200 km/h。

## 性能改进

- 雷达启动校正时间优化，校正时间 < 100 ms。

## 问题修复

- 解决 DCXO ITrim 寄存器配置错误的问题；
- 修复 efuse 读写逻辑、传参、校验错误的问题；
- 修复产测角度校准时，校准数据可能出现符号翻转的问题；
- 修复 MRS6241_P2840_M81 / MRS7241_P2840 在产测性能测试时，由于射频增益过高导致 cube 饱和，进而影响底噪数据的问题。

## 文档更新

### 新增文档

| 序号 | 文档 |
| --- | --- |
| 1 | 《MRS7241-P2840-M81_mmWave_Radar_Module_Datasheet_Vx.x.pdf》 |
| 2 | 《RS7241_Hardware_Design_and_PCB_Layout_Guide_Vx.x.pdf》 |
| 3 | 《MRS7241-P2840-M81_毫米波雷达模组_规格书_Vxxx.pdf》 |
| 4 | 《RS7241_Datasheet_Vx.x_EN.pdf》 |
| 5 | 《RS7241_硬件设计和PCB Layout_指导手册_Vxxx.pdf》 |
| 6 | 《MRS6130-AIP-DEV-V1_mmWare_Radar_Development_Board_User_Guide_Vx.x.pdf》 |
| 7 | 《MRS6240-AIP-DEV-V1_mmWave_Radar_Developmemt_Board_User_Guide_Vx.x.pdf》 |
| 8 | 《RS6x_7x_Key_BOM_Selection_Guide_Vx.x.pdf》 |
| 9 | 《RS6240_Hardware_Design_And_PCB_Layout_Guidelines_Vx.x.pdf》 |
| 10 | 《RS6x_7x_AI_Possumate_Toolkit_User_Guide_EN_Vxxx.pdf》 |
| 11 | 《RS6x_7x_AI_Possumate_Toolkit_使用指南_Vxxx.pdf》 |

### 更新文档

| 序号 | 文档 |
| --- | --- |
| 1 | 《MRS6240-P2512_毫米波雷达模组_规格书_Vxxx.pdf》 |
| 2 | 《MRS6240-P2512_mmWave_Radar_Module_User_Guide_Vx.x.pdf》 |
| 3 | 《RS6x_7x_RadarAnalysisTool_使用手册_Vxxx.pdf》 |
| 4 | 《RS6x_7x_RadarDebugTool_使用手册_Vxxx.pdf》 |
| 5 | 《RS6x_7x_SDK_参考手册_Vxxx.pdf》 |
| 6 | 《RS6x_7x_毫米波雷达_Sample_参考手册_Vxxx.pdf》 |
| 7 | 《RS6x_7x_毫米波雷达_参考手册_Vxxx.pdf》 |
| 8 | 《RS6x_7x_毫米波雷达_点云流程_参考手册_Vxxx.pdf》 |
| 9 | 《RS6x_7x_毫米波雷达开发_快速入门_Vxxx.pdf》 |
| 10 | 《RS6x_7x_毫米波雷达评估_快速入门_Vxxx.pdf》 |
| 11 | 《RS6x_7x_mmWave_Radar_Development_Quick_Start_Guide_Vxxx.pdf》 |
| 12 | 《RS6x_7x_mmWave_Radar_Evaluation_Quick_Start_Guide_Vxxx.pdf》 |
| 13 | 《RS6x_7x_mmWave_Radar_Point_Cloud_Processing_Reference_Manual_Vxxx.pdf》 |
| 14 | 《RS6x_7x_mmWave_Radar_Reference_Manual_Vxxx.pdf》 |
| 15 | 《RS6x_7x_mmWave_Radar_Sample_Reference_Manual_Vxxx.pdf》 |
| 16 | 《RS6x_7x_RadarAnalysisTool_User_Guide_Vxxx.pdf》 |
| 17 | 《RS6x_7x_RadarDebugTool_User_Guide_Vxxx.pdf》 |
| 18 | 《RS6x_7x_SDK_Reference_Manual_Vxxx.pdf》 |
| 19 | 《RS6X_7X_HIF_参考手册_Vx.x.pdf》 |
| 20 | 《RS6x_7x_HIF_Development_Quick_Start_Guide_Vx.x.pdf》 |
| 21 | 《RS6x_7x_HIF_Reference_Manual_Vx.x.pdf》 |
| 22 | 《RS6x_7x_关键BOM选型_指导手册_Vxxx.pdf》 |
| 23 | 《RS6xxx_量产测试_指导手册_Vxxx.pdf》 |
| 24 | 《RS6130_Datasheet_Vxxx_EN.pdf》 |
| 25 | 《RS6130_硬件设计和PCB Layout_指导手册_Vxxx.pdf》 |
| 26 | 《RS6240_Datasheet_Vx.x_EN.pdf》 |
| 27 | 《RS6240_硬件设计和PCB Layout_指导手册_Vxxx.pdf》 |
| 28 | 《RS6241_Datasheet_Vx.x_EN .pdf》 |
| 29 | 《RS6241_硬件设计和PCB Layout_指导手册_Vxxx.pdf》 |
| 30 | 《RS6241_Hardware_Design_and_PCB_Layout_Guide_Vx.x.pdf》 |
| 31 | 《RS6xxx_Production_Testing_Guide_Vx.x.pdf》 |

> 第 23、31 项属于受限资料，名称仅用于说明版本变更，文件需通过商务渠道申请。

## 工具更新

### BurnTool 与 DownloadLib

- 修复雷达以调用 SDK API 的方式进入 upgrade 模式时，烧录工具 BurnTool 发送给 BROM 的复位指令不生效的问题。

### RadarDebugTool

- 支持 7241 平台；
- 界面支持两套配置模式。高速检测模式下可以配置 AB 帧信息；输入最大目标速度后，软件将自动计算，B 帧跟随 A 帧配置计算得出，无需手动配置。

### ProductTestingAnalysisTool

- 支持 7241 平台。

### RadarAnalysisTool

- MRS624x、MRS724x 系列模组新增 AB 帧功能；
- 修改 MRS6130 系列模组起始频率可配置范围为 “58G~63.3G”；
- AB 帧配置：切换 AB 帧时，B 帧的最大测量速度与分辨率会根据 A 帧自动计算得出默认值；设置时 AB 帧的 DopplerFFT 需保持一致，且 B 帧仅能配置最大速度与速度分辨率；
- MRS6130、MRS6240 不支持 AB 帧；MRS6241、MRS7241 支持 AB 帧配置，且默认开启 AB 帧使能。

## 已知问题

- 雷达分析工具配置帧周期过小会出现“数据长度不完整”的问题，应增大帧周期；
- 函数 `pmu_tmr_init` 多核不安全；
- HostDriver 应用层如果丢失一帧数据的最后一个数据包，将会丢失该帧数据。
