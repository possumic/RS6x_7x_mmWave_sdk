# Quick start

This page gets you up and running with the RS6x / RS7x mmWave radar SDK as quickly as possible. For the complete steps for a specific module, development board or application, refer to the PDF manuals in the SDK archive. This page is meant to establish the correct sequence and a document index.

## 1. Prerequisites

- A Windows PC (RadarAnalysisTool, RadarDebugTool and BurnTool in the current release are Windows applications);
- A Possumic mmWave radar module or development board, with the corresponding USB / UART connection;
- The [latest SDK archive](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest);
- At least 1 GB of free disk space is recommended (the archive is about 210 MiB and expands to about 365 MiB).

## 2. Verify the download (optional)

Most users can skip this step and go straight to extraction. Verify only if the download was interrupted, the file came from a third-party mirror, or your production process requires traceability.

1. Open the [Releases page](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) and download `RS6x_7x_mmWave_sdk_V2.1.3.zip`.
2. In PowerShell, compute the hash:

   ```powershell
   Get-FileHash -Algorithm SHA256 .\RS6x_7x_mmWave_sdk_V2.1.3.zip
   ```

3. Compare the result with [SHA256SUMS](../metadata/SHA256SUMS) in the repository `metadata/` directory. The current expected value is:

   ```text
   029fed3f11e53eb12d3fcceeb063c0c43b35f5defa5527a56d73630bb894e276
   ```

## 3. Extract

Extract to a path with **no Chinese characters, spaces or special characters**, for example:

```text
D:\Possumic\RS6x_7x_mmWave_sdk_V2.1.3
```

If Chinese file names appear garbled after extraction, re-extract with a tool that supports GBK file names, such as 7-Zip. See [PACKAGE_LAYOUT_EN.md](PACKAGE_LAYOUT_EN.md) for the directory layout.

## 4. Read this document first

Choose a getting-started guide based on your goal (all are under `Software_Kit/01_Document/`):

| Goal | Chinese document | English document |
| --- | --- | --- |
| Evaluate a module / view point clouds quickly | `CN/RS6x_7x_毫米波雷达评估_快速入门_V1.6.pdf` | `EN/RS6x_7x_mmWave_Radar_Evaluation_Quick_Start_Guide_V1.6.pdf` |
| Start software development | `CN/RS6x_7x_毫米波雷达开发_快速入门_V1.5.pdf` | `EN/RS6x_7x_mmWave_Radar_Development_Quick_Start_Guide_V1.5.pdf` |
| HIF communication development | `CN/RS6x_7x_HIF开发_快速入门_V1.2.pdf` | `EN/RS6x_7x_HIF_Development_Quick_Start_Guide_V1.2.pdf` |
| API reference | `CN/RS6x_7x_SDK_参考手册_V1.4.pdf` | `EN/RS6x_7x_SDK_Reference_Manual_V1.4.pdf` |
| Point cloud processing | `CN/RS6x_7x_毫米波雷达_点云流程_参考手册_V1.3.pdf` | `EN/RS6x_7x_mmWave_Radar_Point_Cloud_Processing_Reference_Manual_V1.3.pdf` |

## 5. Connect the hardware

1. Power the board/module correctly and connect the UART / SPI and other interfaces as described in the hardware documents; wiring definitions are in the hardware design and module manuals under `Hardware_Kit/01_Document/`.
2. Install the USB serial driver:

   - Dual-UART boards: `Software_Kit/03_Tool/USB Serial Driver/CH343SER for dual uart.ZIP`
   - UART / SPI / I2C adapters: `Software_Kit/03_Tool/USB Serial Driver/ch347driver for uart spi_i2c.zip`

3. Confirm the assigned COM port in Device Manager.

## 6. Configure and observe

1. Extract and run the debug tool in `Software_Kit/03_Tool/RadarDebugTool/RadarDebugTool_V1.0.2.4.7z`, then select the target platform (RS6130 / RS6240 / RS6241 / RS7241) and serial port;
2. Load the parameter configuration for the target application, send it and start detection;
3. Extract and run the analysis tool for your language under `Software_Kit/03_Tool/RadarAnalysisTool/` to view point clouds and target output;
4. If a frame period that is too short causes "incomplete data length", increase the frame period (see known issues in [CHANGELOG.md](CHANGELOG.md)).

## 7. Develop and flash

- SDK source entry point: `Software_Kit/02_SDK/psdf_sdk/`, with main subdirectories `project`, `platform`, `kernel`, `libs`, `subsys` and `ai_possumate`;
- Example projects: `basic`, `driver`, `hello_word`, `mmwave` and `subsys` under `psdf_sdk/project/`;
- Build environment, project structure and API reference: `RS6x_7x_SDK_Reference_Manual_V1.4.pdf`;
- Firmware flashing: use `Software_Kit/03_Tool/BurnTool/BurnTool_V1.1.1.2.7z` with `DownloadLib`; see `RS6x_7x_Firmware_Download_Development_Manual_V1.10.pdf` for the detailed procedure;
- Pre-built images: `Software_Kit/04_Image/`, named `<application>_<module>_<version>.img`, for example `ObstacleAvoidance_mrs6241_p2840_hs.img`.

## 8. Host integration examples

`Software_Kit/03_Tool/HostSample/` provides:

- `ESP32S3_HostDriver_c.zip`: ESP32-S3 host example in C;
- `Linux_HostDriver_c.zip`: Linux host example in C;
- `Linux_HostDriver_python.zip`: Linux host example in Python.

For HIF protocol details, see `RS6x_7x_HIF_Reference_Manual_V1.3.pdf`.

## Need help?

First check [SUPPORTED_DEVICES_EN.md](SUPPORTED_DEVICES_EN.md) to confirm chip/module support, then open an issue including:

- SDK version and internal version ID (from `version.json`);
- Chip model, module model and development board version;
- Tools and versions used, and the operating system;
- Full logs, parameter configuration and minimal reproduction steps.
