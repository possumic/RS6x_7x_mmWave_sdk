Release Notes:
=============
* V2.1.3_R0.0_M0.0.0.0 *
----------------------------
Feature(CN):
    * Added the AI_Possumate tool, supporting AI Agent access for fully automated development;
    * RS624x/RS7241 added radar application scenario ObstacleAvoidance Sample support for robot obstacle avoidance, UAV and other applications;
    * Added CAN Driver;
    * Added HIF extended header function to improve single-frame message throughput;
    * Added IO-Wake-up function;
    * Added OTA function;
    * Added elevation and azimuth filtering function;
    * Added GPADC Driver;
    * Added Linux HIF Host Sample;
    * Firmware supports adaptive bandwidth calibration, optimizes radar noise floor, and reduces spurious points;
    * Firmware supports adaptive gain + DRR, improving target power dynamic range;
    * Firmware supports high-speed mobile platforms, supports velocity ambiguity resolution, and supports a maximum target speed of ±200 km/h.

Perf(CN):
    * Optimized radar startup calibration time (calibration time <100 ms).

Fix(CN):
    * Fixed the issue of incorrect DCXO ITrim register configuration;
    * Fixed issues with efuse read/write logic, parameter passing, and verification errors;
    * Fixed the issue where calibration data may experience sign flipping during production-test angle calibration;
    * Fixed the issue for MRS6241_P2840_M81/MRS7241_P2840 where, during production-test performance testing, excessively high RF gain caused cube saturation and thereby affected noise floor data.

DOC(CN):
    * Added document 《MRS7241-P2840-M81_mmWave_Radar_Module_Datasheet_Vx.x.pdf》;
    * Added document 《RS7241_Hardware_Design_and_PCB_Layout_Guide_Vx.x.pdf》;
    * Added document 《MRS7241-P2840-M81_毫米波雷达模组_规格书_Vxxx.pdf》;
    * Added document 《RS7241_Datasheet_Vx.x_EN.pdf》;
    * Added document 《RS7241_硬件设计和PCB Layout_指导手册_Vxxx.pdf》;
    * Added document 《MRS6130-AIP-DEV-V1_mmWare_Radar_Development_Board_User_Guide_Vx.x.pdf》;
    * Added document 《MRS6240-AIP-DEV-V1_mmWave_Radar_Developmemt_Board_User_Guide_Vx.x.pdf》;
    * Added document 《RS6x_7x_Key_BOM_Selection_Guide_Vx.x.pdf》;
    * Added document 《RS6240_Hardware_Design_And_PCB_Layout_Guidelines_Vx.x.pdf》;
    * Added document 《RS6x_7x_AI_Possumate_Toolkit_User_Guide_EN_Vxxx.pdf》;
    * Added document 《RS6x_7x_AI_Possumate_Toolkit_使用指南_Vxxx.pdf》;
    * Updated document 《MRS6240-P2512_毫米波雷达模组_规格书_Vxxx.pdf》;
    * Updated document 《MRS6240-P2512_mmWave_Radar_Module_User_Guide_Vx.x.pdf》;
    * Updated document 《RS6x_7x_RadarAnalysisTool_使用手册_Vxxx.pdf》;
    * Updated document 《RS6x_7x_RadarDebugTool_使用手册_Vxxx.pdf》;
    * Updated document 《RS6x_7x_SDK_参考手册_Vxxx.pdf》;
    * Updated document 《RS6x_7x_毫米波雷达_Sample_参考手册_Vxxx.pdf》;
    * Updated document 《RS6x_7x_毫米波雷达_参考手册_Vxxx.pdf》;
    * Updated document 《RS6x_7x_毫米波雷达_点云流程_参考手册_Vxxx.pdf》;
    * Updated document 《RS6x_7x_毫米波雷达开发_快速入门_Vxxx.pdf》;
    * Updated document 《RS6x_7x_毫米波雷达评估_快速入门_Vxxx.pdf》;
    * Updated document 《RS6x_7x_mmWave_Radar_Development_Quick_Start_Guide_Vxxx.pdf》;
    * Updated document 《RS6x_7x_mmWave_Radar_Evaluation_Quick_Start_Guide_Vxxx.pdf》;
    * Updated document 《RS6x_7x_mmWave_Radar_Point_Cloud_Processing_Reference_Manual_Vxxx.pdf》;
    * Updated document 《RS6x_7x_mmWave_Radar_Reference_Manual_Vxxx.pdf》;
    * Updated document 《RS6x_7x_mmWave_Radar_Sample_Reference_Manual_Vxxx.pdf》;
    * Updated document 《RS6x_7x_RadarAnalysisTool_User_Guide_Vxxx.pdf》;
    * Updated document 《RS6x_7x_RadarDebugTool_User_Guide_Vxxx.pdf》;
    * Updated document 《RS6x_7x_SDK_Reference_Manual_Vxxx.pdf》;
    * Updated document 《RS6X_7X_HIF_参考手册_Vx.x.pdf》;
    * Updated document 《RS6x_7x_HIF_Development_Quick_Start_Guide_Vx.x.pdf》;
    * Updated document 《RS6x_7x_HIF_Reference_Manual_Vx.x.pdf》;
    * Updated document 《RS6x_7x_关键BOM选型_指导手册_Vxxx.pdf》;
    * Updated document 《RS6xxx_量产测试_指导手册_Vxxx.pdf》;
    * Updated document 《RS6130_Datasheet_Vxxx_EN.pdf》;
    * Updated document 《RS6130_硬件设计和PCB Layout_指导手册_Vxxx.pdf》;
    * Updated document 《RS6240_Datasheet_Vx.x_EN.pdf》;
    * Updated document 《RS6240_硬件设计和PCB Layout_指导手册_Vxxx.pdf》;
    * Updated document 《RS6241_Datasheet_Vx.x_EN .pdf》;
    * Updated document 《RS6241_硬件设计和PCB Layout_指导手册_Vxxx.pdf》;
    * Updated document 《RS6241_Hardware_Design_and_PCB_Layout_Guide_Vx.x.pdf》;
    * Updated document 《RS6xxx_Production_Testing_Guide_Vx.x.pdf》.

Tool(CN):
    * Updated BurnTool and DownloadLib:
        * Fixed the issue where, when the radar enters upgrade mode by calling SDK API, the reset command sent to BROM by the burning tool burntool does not take effect;
    * Updated RadarDebugTool:
        * Supports the 7241 platform;
        * The UI supports two configuration modes. In high-speed detection mode, AB frame information can be configured. After the maximum target speed is entered, the software will automatically calculate it. The B frame is calculated following the A frame configuration, with no manual configuration required;
    * Updated ProductTestingAnalysisTool;
        * Supports the 7241 platform;
    * Updated RadarAnalysisTool:
        * Added AB frame function for MRS624x and MRS724x series modules;
        * Changed the configurable start frequency range of MRS6130 series modules to “58G~63.3G”;
        * AB frame configuration: When switching AB frames, the maximum measurement speed and resolution of the B frame are calculated by default based on the A frame. During setting, the DopplerFFT of the AB frames must remain consistent, and the B frame can only be configured with maximum speed and speed resolution;
        * MRS6130 and 6240 do not support AB frames; 6241 and 7241 support AB frame configuration and AB frame enable is enabled by default.

Known BUGs(CN):
    * If the frame period configured in the radar analysis tool is too small, the “incomplete data length” problem will occur; the frame period should be increased;
    * The function pmu_tmr_init is not multi-core safe;
    * In the HostDriver application layer, if the last data packet of a frame is lost, that frame data will be lost.

Feature(CN):
    * 增加AI_Possumate工具，支持AI Agent接入全自动开发；
    * RS624x/RS7241 增加雷达应用场景ObstacleAvoidance Sample支持机器人避障、无人机等应用
    * 增加CAN Driver；
    * 增加HIF扩展头功能以提升单帧报文的吞吐量；
    * 增加IO-Wake-up功能；
    * 增加OTA功能；
    * 增加俯仰角和方位角过滤功能；
    * 增加GPADC Driver；
    * 增加Linux HIF Host Sample；
    * 固件支持自适应带宽校正，优化雷达底噪，减少杂点；
    * 固件支持自适应增益+DRR，提升目标功率动态范围；
    * 固件支持高速移动平台，支持速度解模糊，最大目标速度支持 ±200Km/h。

Perf(CN):
    * 雷达启动校正时间优化（校正时间<100ms）。

Fix(CN):
    * 解决DCXO ITrim寄存器配置错误的问题；
    * 修复efuse读写逻辑、传参、校验错误的问题；
    * 修复产测角度校准时，校准数据可能出现符号翻转的问题；
    * 修复MRS6241_P2840_M81/MRS7241_P2840，在产测性能测试时，由于射频增益过高导致cube饱和，进而影响底噪数据的问题。

DOC(CN):
    * 新增文档《MRS7241-P2840-M81_mmWave_Radar_Module_Datasheet_Vx.x.pdf》；
    * 新增文档《RS7241_Hardware_Design_and_PCB_Layout_Guide_Vx.x.pdf》；
    * 新增文档《MRS7241-P2840-M81_毫米波雷达模组_规格书_Vxxx.pdf》；
    * 新增文档《RS7241_Datasheet_Vx.x_EN.pdf》；
    * 新增文档《RS7241_硬件设计和PCB Layout_指导手册_Vxxx.pdf》；
    * 新增文档《MRS6130-AIP-DEV-V1_mmWare_Radar_Development_Board_User_Guide_Vx.x.pdf》；
    * 新增文档《MRS6240-AIP-DEV-V1_mmWave_Radar_Developmemt_Board_User_Guide_Vx.x.pdf》；
    * 新增文档《RS6x_7x_Key_BOM_Selection_Guide_Vx.x.pdf》；
    * 新增文档《RS6240_Hardware_Design_And_PCB_Layout_Guidelines_Vx.x.pdf》；
    * 新增文档《RS6x_7x_AI_Possumate_Toolkit_User_Guide_EN_Vxxx.pdf》；
    * 新增文档《RS6x_7x_AI_Possumate_Toolkit_使用指南_Vxxx.pdf》；
    * 更新文档《MRS6240-P2512_毫米波雷达模组_规格书_Vxxx.pdf》；
    * 更新文档《MRS6240-P2512_mmWave_Radar_Module_User_Guide_Vx.x.pdf》；
    * 更新文档《RS6x_7x_RadarAnalysisTool_使用手册_Vxxx.pdf》；
    * 更新文档《RS6x_7x_RadarDebugTool_使用手册_Vxxx.pdf》；
    * 更新文档《RS6x_7x_SDK_参考手册_Vxxx.pdf》；
    * 更新文档《RS6x_7x_毫米波雷达_Sample_参考手册_Vxxx.pdf》；
    * 更新文档《RS6x_7x_毫米波雷达_参考手册_Vxxx.pdf》；
    * 更新文档《RS6x_7x_毫米波雷达_点云流程_参考手册_Vxxx.pdf》；
    * 更新文档《RS6x_7x_毫米波雷达开发_快速入门_Vxxx.pdf》；
    * 更新文档《RS6x_7x_毫米波雷达评估_快速入门_Vxxx.pdf》；
    * 更新文档《RS6x_7x_mmWave_Radar_Development_Quick_Start_Guide_Vxxx.pdf》；
    * 更新文档《RS6x_7x_mmWave_Radar_Evaluation_Quick_Start_Guide_Vxxx.pdf》；
    * 更新文档《RS6x_7x_mmWave_Radar_Point_Cloud_Processing_Reference_Manual_Vxxx.pdf》；
    * 更新文档《RS6x_7x_mmWave_Radar_Reference_Manual_Vxxx.pdf》；
    * 更新文档《RS6x_7x_mmWave_Radar_Sample_Reference_Manual_Vxxx.pdf》；
    * 更新文档《RS6x_7x_RadarAnalysisTool_User_Guide_Vxxx.pdf》；
    * 更新文档《RS6x_7x_RadarDebugTool_User_Guide_Vxxx.pdf》；
    * 更新文档《RS6x_7x_SDK_Reference_Manual_Vxxx.pdf》；
    * 更新文档《RS6X_7X_HIF_参考手册_Vx.x.pdf》；
    * 更新文档《RS6x_7x_HIF_Development_Quick_Start_Guide_Vx.x.pdf》；
    * 更新文档《RS6x_7x_HIF_Reference_Manual_Vx.x.pdf》；
    * 更新文档《RS6x_7x_关键BOM选型_指导手册_Vxxx.pdf》；
    * 更新文档《RS6xxx_量产测试_指导手册_Vxxx.pdf》；
    * 更新文档《RS6130_Datasheet_Vxxx_EN.pdf》；
    * 更新文档《RS6130_硬件设计和PCB Layout_指导手册_Vxxx.pdf》；
    * 更新文档《RS6240_Datasheet_Vx.x_EN.pdf》；
    * 更新文档《RS6240_硬件设计和PCB Layout_指导手册_Vxxx.pdf》；
    * 更新文档《RS6241_Datasheet_Vx.x_EN .pdf》；
    * 更新文档《RS6241_硬件设计和PCB Layout_指导手册_Vxxx.pdf》；
    * 更新文档《RS6241_Hardware_Design_and_PCB_Layout_Guide_Vx.x.pdf》；
    * 更新文档《RS6xxx_Production_Testing_Guide_Vx.x.pdf》。

Tool(CN):
    * 更新BurnTool和DownloadLib：
        * 修复雷达以调用SDK API的方式进入upgrade模式，使用烧录工具burntool发送给BROM的复位指令不生效的问题；
    * 更新RadarDebugTool：
        * 支持7241平台；
        * 界面支持两套配置模式，高速检测模式下可以配置AB帧信息，输入最大目标速度后，软件将自动进行计算，B帧跟随A帧配置计算得出，无需手动配置；
    * 更新ProductTestingAnalysisTool；
        * 支持7241平台；
    * 更新RadarAnalysisTool：
        * MRS624x、MRS724x系列模组新增AB帧功能；
        * 修改MRS6130系列模组起始频率可配置范围为“58G~63.3G”；
        * AB帧配置：切换AB帧的时候，B帧的最大测量速度与分辨率会根据A帧进行计算得出默认值，在设置的时候AB帧的DopplerFFT需要保持一致，且B帧仅能配置最大速度与速度分辨率；
        * MRS6130,6240不支持AB帧，6241,7241支持AB帧配置且默认启动AB帧使能。

Known BUGs(CN):
    * 雷达分析工具配置帧周期过小会出现“数据长度不完整”的问题，应增大帧周期；
    * 函数pmu_tmr_init多核不安全；
    * HostDriver应用层，如果丢失这一帧数据的最后一个数据包，将会丢失该帧数据。
