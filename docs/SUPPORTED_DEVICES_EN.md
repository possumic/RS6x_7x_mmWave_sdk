# Chip, module and development board support matrix

This page is compiled from the documents and firmware images in the V2.1.3 release archive, to help you quickly confirm whether your hardware is covered by this SDK. For final specifications, frequency bands, pinout and antenna design, refer to the latest PDFs in `Hardware_Kit/01_Document/` and `Software_Kit/01_Document/`.

## SoC families

| SoC | Representative modules in the archive | Development / evaluation boards in the archive | Notes |
| --- | --- | --- | --- |
| RS6130 | MRS6130-P1806, MRS6130-P1812 | MRS6130-AIP-DEV-V1 | Datasheet, module manual, hardware design and PCB layout guides provided |
| RS6240 | MRS6240-P2512 | MRS6240-AIP-DEV-V1 | Datasheet, module manual and hardware design guide provided |
| RS6241 | MRS6241-P2828-M62, MRS6241-P2840-M81 | MRSx241-DEV-V1 | V2.1.3 adds AB-frame support and an obstacle avoidance example |
| RS7241 | MRS7241-P2840-M81 | See hardware documents in the archive | V2.1.3 adds AB frames and an obstacle avoidance example, plus a Linux HIF host sample |

## Firmware image applications in the archive

Pre-built images in `Software_Kit/04_Image/`, by application and module, include:

| Application | Example modules covered |
| --- | --- |
| ObstacleAvoidance | MRS6240-HS, MRS6241-P2828, MRS7241-P2828-HS |
| Posture | MRS6130-P1812, MRS6240-P2512, MRS6241-P2828, MRS7241-P2828-HS |
| ReportDataCube1D | MRS6130-P1806 / P1812, MRS6240-P2512, MRS6241-P2828 / P2840, MRS7241-P2828-HS / P2840-HS |
| ReportDataCube2D | MRS6130-P1806 / P1812, MRS6240-P2512, MRS6241-P2828 / P2840, MRS7241-P2828-HS / P2840-HS |
| Sleep (low power) | MRS6130-P1812, MRS6240-P2512, MRS6241-P2828, MRS7241-P2828-HS |
| Tracking | MRS6130-P1806 / P1812, MRS6240-P2512, MRS6241-P2828 / P2840, MRS7241-P2828-HS / P2840-HS |
| Vehicle | MRS6241-P2840-HS, MRS7241-P2840-HS |
| RadarAnalysis | MRS6130-P1806 / P1812, MRS6240-P2512, MRS6241-P2828, MRS6241-P2840-HS, MRS7241-P2828-HS / P2840-HS |

> Labels such as "MRS6240-HS" come from shorthand in image file names. Check the corresponding module specification and release notes before any concrete operation.

## AB-frame support (V2.1.3)

- **Supported**: MRS624x (including MRS6241) and MRS724x families, with AB frames enabled by default;
- **Not supported**: MRS6130 and MRS6240;
- When switching AB frames, the maximum velocity and velocity resolution of frame B are automatically computed as defaults based on frame A;
- The DopplerFFT configuration must stay consistent between frames; only the maximum velocity and velocity resolution of frame B can be configured;
- The configurable start frequency range of the MRS6130 family is adjusted to **58 GHz – 63.3 GHz**.

## Version compatibility and upgrades

When upgrading from an older version, check the following:

1. Additions, changes and known issues for your chip family in [Release Notes.md](../Release%20Notes.md);
2. Whether the module model and hardware version in the firmware image file name match your hardware;
3. Whether RadarDebugTool / RadarAnalysisTool need to be upgraded to the versions in the V2.1.3 archive;
4. Whether API changes (such as CAN Driver, GPADC Driver and the HIF extension header) affect existing projects;
5. Whether the production test flow is affected by the efuse and angle calibration fixes.

For more background, see [Release Notes](../Release%20Notes.md#english) and the [release and versioning policy](RELEASING_EN.md).
