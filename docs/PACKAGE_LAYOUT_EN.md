# SDK archive layout

The unpacked V2.1.3 release snapshot is available in [`sdk/V2.1.3/`](../sdk/V2.1.3/). You can also download the [latest release](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) ZIP and extract it yourself. You will see the following structure:

```text
RS6x_7x_mmWave_sdk_V2.1.3/
├── Hardware_Kit/
│   └── 01_Document/
│       ├── CN/                      # Chinese hardware documents
│       └── EN/                      # English hardware documents
├── Software_Kit/
│   ├── 01_Document/
│   │   ├── CN/                      # Chinese SDK / algorithm / tool guides
│   │   └── EN/                      # English SDK / algorithm / tool guides
│   ├── 02_SDK/
│   │   └── psdf_sdk/
│   │       ├── project/             # Examples and projects
│   │       ├── platform/            # Platform and chip-specific code
│   │       ├── kernel/              # Kernel-related code
│   │       ├── libs/                # Libraries
│   │       ├── subsys/              # Subsystems
│   │       ├── ai_possumate/        # AI Possumate toolchain
│   │       └── tools/               # Embedded Python environment and scripts
│   ├── 03_Tool/
│   │   ├── BurnTool/                # Flashing tool
│   │   ├── DownloadLib/             # Download library
│   │   ├── RadarDebugTool/          # Radar debugging and parameter configuration
│   │   ├── RadarAnalysisTool/       # Point cloud and target data analysis
│   │   ├── HifMsgDataCollectionLib/ # HIF data collection library
│   │   ├── HostSample/              # MCU / Linux host examples
│   │   └── USB Serial Driver/       # USB serial drivers
│   └── 04_Image/                    # Pre-built firmware images
├── Release_Notes.txt                # Original official release notes
└── filelist.txt                     # Archive directory listing
```

## How to use each part

| Directory | Purpose | Typical action |
| --- | --- | --- |
| `Hardware_Kit/01_Document` | Chip datasheets, hardware design guides, PCB layout guides, module specifications and development board user guides | Required reading before hardware design; confirm power, interfaces and antenna layout |
| `Software_Kit/01_Document` | SDK reference manual, HIF manual, quick start guides, point cloud processing and tool guides | Read via the index in [QUICK_START_EN.md](QUICK_START_EN.md) before development |
| `Software_Kit/02_SDK/psdf_sdk` | SDK source code and example projects | Start from `project/`, build and debug with the SDK reference manual |
| `Software_Kit/03_Tool` | Flashing, debugging, analysis, host examples and drivers | Install drivers first, then tune parameters, then flash firmware |
| `Software_Kit/04_Image` | Pre-built `.img` firmware for platforms/applications | Flash with BurnTool; the file name identifies the application and module |
| `Release_Notes.txt` | Full official release notes (Chinese and English) | Check additions, fixes and known issues before upgrading |

## Firmware image naming

Files in `Software_Kit/04_Image/` typically follow:

```text
<application>_<module>_<version_id>.img
```

For example:

- `ObstacleAvoidance_mrs6241_p2840_hs.img`
- `Posture_mrs6130_p1812.img`
- `ReportDataCube1D_mrs7241_p2840_hs.img`
- `Tracking_mrs6240_p2512.img`

Suffixes such as `hs` denote a specific configuration variant; refer to the corresponding module documentation and release notes.

## About file name encoding

Some Chinese file names in the archive use GBK encoding. Certain extraction tools on Windows may display them as garbled text. If this happens, re-extract with 7-Zip, or prefer the English documents in the same directories.

## Why the full SDK is not in the Git repository

- The archive is 220 MB, expands to 365 MB and contains over 6,000 files, most of which are the embedded Python runtime and tools;
- Committing it directly would make every clone and the history very heavy, and the repository would keep growing with each release;
- GitHub Release natively supports large files, download statistics, release notes and permanent download links, which suits SDK distribution better.

`sdk/V2.1.3/` is a browsable unpacked snapshot for searching source code, documents and tool configuration; [GitHub Release](https://github.com/possumic/RS6x_7x_mmWave_sdk/releases/latest) still provides the official ZIP, checksums and download statistics. See [RELEASING_EN.md](RELEASING_EN.md) for the release process.
