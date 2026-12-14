# CDK development environment (C-Sky Development Kit)

> Building and debugging the projects in this SDK requires the CDK IDE. The `.cdkproj` projects under `Software_Kit/02_SDK/psdf_sdk/project` in the SDK archive are opened with CDK. This page covers the version, how to obtain it and the installation steps.

## Version information

| Item | Value |
| --- | --- |
| Name | C-Sky Development Kit (CDK) |
| Version | **V2.24.11** (build ID `20250612-1933`) |
| Platform | Windows (InstallShield installer `setup.exe`) |
| Companion SDK | RS6x_7x mmWave SDK V2.1.3 (this repository) |
| File name | `cdk-windows-V2.24.11-20250612-1933.zip` |
| Size | 1,656,719,000 bytes (about **1.54 GiB / 1.58 GB**) |

## How to obtain it

The CDK installer is large (about 1.58 GB), is **not bundled with the SDK source package and is not tracked in Git**. Get it from the official download page:

- Official download page: <https://www.possumic.com/en/download> (look for the CDK / development environment entry)
- For a direct link or an offline copy, contact: <sales@possumic.com>

> Maintainer note: once a stable direct link is published on the official OSS, the download page link above can be replaced with an `https://zhenghewx.oss-cn-guangzhou.aliyuncs.com/...` URL. Keep the checksum in this page consistent with the online file.

## Installation steps

1. Download the installer from the official download page;
2. Extract to a path with **no Chinese characters or spaces**, for example `D:\Possumic\CDK\`;
3. From the extracted directory, run `setup.exe` and follow the wizard (the installer contains gnupg, 7-Zip, md5deep and other utilities);
4. After installation, launch CDK and open a `.cdkproj` project under `Software_Kit/02_SDK/psdf_sdk/project` via `File → Open`;
5. See the `RS6x_7x SDK Reference Manual` and the quick start guide for each chip for build, download and debug instructions.

## FAQ

| Issue | Resolution |
| --- | --- |
| Opening a project reports a path error | Place both the SDK and CDK in paths with no Chinese characters or spaces |
| Installer blocked by security software | The installer contains `gpg.exe`, `7za.exe` and `md5deep.exe` for signing/verification, from the official CDK package; verify the signature and allow it |
| Downloaded version does not match the SDK | Use V2.24.11 as listed on this page; changes to the pairing are reflected here and in the Release Notes |
| Cannot find a `.cdkproj` file | Confirm you extracted the full SDK archive (the `Software_Kit/02_SDK/psdf_sdk/project` directory exists) |

## Third-party notice

CDK is provided by **C-Sky** (installer metadata: `CompanyName=C-Sky`, `CompanyURL=https://www.xrvvm.cn/`). It is a third-party integrated development environment, not developed by Possumic. Its installation and use are subject to C-Sky's applicable license agreement; Possumic only provides guidance on obtaining the version paired with the RS6x/RS7x SDK. The SDK itself is licensed under the repository root [LICENSE](../LICENSE).

<details>
<summary>Verify the installer (optional — for production or suspect sources)</summary>

Normally you can install directly after downloading from the official page. Verify only if the download was interrupted, the file came from a third party, or your production environment requires traceability:

- Official SHA-256: `1da2d1d2e46547dc5ff332c395cef61f8adb64f8a3df04028cd95f1c24be585f`
- Windows PowerShell: `Get-FileHash -Algorithm SHA256 .\cdk-windows-V2.24.11-20250612-1933.zip`
- Linux / macOS / Git Bash: `sha256sum cdk-windows-V2.24.11-20250612-1933.zip`

A matching result confirms the file is intact and unmodified.

</details>
