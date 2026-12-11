# Changelog

All notable changes to the RS6x_7x mmWave SDK are documented here. This file follows the spirit of [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and the project uses [semantic version tags](docs/RELEASING.md).

For the complete, unabridged vendor notes, see [Release Notes.md](Release%20Notes.md).

## [Unreleased]

Planned improvements to this repository and documentation. SDK changes will be listed here when the next release is prepared.

## [2.1.3] - 2026-12-11

Internal identifier: `V2.1.3_R0.0_M0.0.0.0`

### Added

- AI_Possumate toolkit with AI Agent access for automated development.
- ObstacleAvoidance sample for RS624x / RS7241, targeting robotics obstacle avoidance and UAV applications.
- CAN driver, GPADC driver, IO wake-up and OTA support.
- HIF extended header for higher single-frame message throughput.
- Elevation and azimuth filtering.
- Linux HIF host sample.
- New datasheets, hardware design guides and evaluation board user guides for RS7241 / RS6130 / RS6240 / RS6241.

### Changed / Performance

- Firmware: adaptive bandwidth calibration to reduce noise floor and spurious points.
- Firmware: adaptive gain + DRR to improve target power dynamic range.
- Firmware: support for high-speed platforms and velocity ambiguity resolution up to ±200 km/h.
- Radar startup calibration time optimized to under 100 ms.
- BurnTool and DownloadLib: fixed reset command issue when entering upgrade mode via SDK API.
- RadarDebugTool: added RS7241 support and AB-frame configuration in high-speed detection mode.
- RadarAnalysisTool: added AB-frame support for MRS624x / MRS724x; start frequency range for MRS6130 changed to 58–63.3 GHz.
- ProductTestingAnalysisTool: added RS7241 support.

### Fixed

- Incorrect DCXO ITrim register configuration.
- efuse read/write logic, parameter passing and verification errors.
- Sign flip of calibration data during production angle calibration.
- RF gain saturation on MRS6241_P2840_M81 / MRS7241_P2840 affecting noise floor data in production tests.

### Documentation

- Added and updated more than 40 Chinese and English documents covering SDK reference, HIF, point-cloud processing, quick start, hardware design, BOM selection and production testing.

### Known issues

- Too-small frame period in RadarAnalysisTool can cause "incomplete data length"; increase the frame period.
- `pmu_tmr_init` is not multi-core safe.
- In the HostDriver application layer, losing the last packet of a frame causes the whole frame to be lost.

[Unreleased]: https://github.com/possumic/RS6x_7x_mmWave_sdk/compare/v2.1.3...HEAD
[2.1.3]: https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest
