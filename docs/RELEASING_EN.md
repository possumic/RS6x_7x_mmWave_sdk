# Release and versioning policy

This document defines version naming, branching and the release process for the RS6x_7x mmWave SDK. The goals are: users can always find the latest stable version, upgrades are verifiable and traceable, and old versions are never silently overwritten.

## 1. Version naming

| Scenario | Format | Example |
| --- | --- | --- |
| Public SDK version | `Vx.y.z` | `V2.1.3` |
| Internal archive ID | `Vx.y.z_R..._M...` | `V2.1.3_R0.0_M0.0.0.0` |
| Git tag / Release tag | `vx.y.z` | `v2.1.3` |
| Pre-release version | `vx.y.z-rc.n` | `v2.2.0-rc.1` |
| Archive file name | `RS6x_7x_mmWave_sdk_Vx.y.z.zip` | `RS6x_7x_mmWave_sdk_V2.1.3.zip` |

Rules:

- `MAJOR`: incompatible API, platform or project structure changes;
- `MINOR`: new features or new chip/module support, backward compatible;
- `PATCH`: bug fixes, documentation corrections and minor tool updates;
- Once published, a tag must not be modified or deleted; issue a new `PATCH` version for corrections;
- The `main` branch always points to the current stable documentation and the latest version metadata.

## 2. Roles of the repository and the release archive

- **Git repository**: README, Release Notes (including change summary), version metadata, documentation and Issue/PR templates;
- **GitHub Release**: the full SDK archive, checksum file, release notes and download links.

Do not commit binary files larger than 100 MB directly into Git; do not delete or overwrite old Releases. This keeps the repository from growing linearly with the number of versions.

## 3. Pre-release checklist

1. Confirm the change type (MAJOR / MINOR / PATCH) and determine the version number;
2. Compile [Release_Notes.md](../Release_Notes.md), including at least: new features, performance improvements, bug fixes, documentation updates, tool updates and known issues;
3. Update `Release_Notes.md` with a brief Chinese/English summary of user-facing changes;
4. Update `version.json`: `version`, `internal_version`, `release_tag`, `released_at`, `asset.sha256` and `asset.size_bytes`;
5. Update `metadata/SHA256SUMS`, and the version badge and table at the top of the README;
6. Update [SUPPORTED_DEVICES_EN.md](SUPPORTED_DEVICES_EN.md) if chips, modules or image applications were added;
7. Update [PACKAGE_LAYOUT_EN.md](PACKAGE_LAYOUT_EN.md) if the directory structure changed;
8. Package in a clean directory, with the top-level folder named `RS6x_7x_mmWave_sdk_Vx.y.z`;
9. Generate the checksum and upload it with the archive:

   ```powershell
   Get-FileHash -Algorithm SHA256 .\RS6x_7x_mmWave_sdk_Vx.y.z.zip
   ```

10. Confirm the archive extracts correctly on Windows, Chinese file names are intact, and key PDFs and `.img` files are present.

## 4. Release steps

```bash
# 1. Commit documentation and version metadata
git add .
git commit -m "release: vX.Y.Z"
git push origin main

# 2. Create an immutable tag
git tag -a vX.Y.Z -m "RS6x_7x mmWave SDK vX.Y.Z"
git push origin vX.Y.Z
```

Then create the Release on the GitHub web UI or via the API:

- Tag: `vX.Y.Z`;
- Title: `RS6x_7x mmWave SDK vX.Y.Z`;
- Body: paste the corresponding version content from `Release_Notes.md` and include the checksum from `metadata/SHA256SUMS`;
- Assets: upload `RS6x_7x_mmWave_sdk_Vx.y.z.zip` and `metadata/SHA256SUMS`;
- For a stable release select **Set as a latest release**; for a pre-release select **Set as a pre-release**;
- After publishing, verify the download link and checksum in a private browsing window.

## 5. V2.1.3 release record

| Item | Value |
| --- | --- |
| Public version | V2.1.3 |
| Tag | `v2.1.3` |
| Archive | `RS6x_7x_mmWave_sdk_V2.1.3.zip` |
| Size | 220,096,732 bytes |
| SHA-256 | `029fed3f11e53eb12d3fcceeb063c0c43b35f5defa5527a56d73630bb894e276` |

History note: this archive was originally created with the generic tag `SDK`. For easier version management, stable releases are migrated to the semantic tag `v2.1.3`, with `v2.1.4`, `v2.2.0` and so on used subsequently. The `releases/latest` link is unaffected by tag naming, and users are encouraged to use it.

## 6. Handling old versions

- Keep old Releases available for download; do not delete them;
- Add a "Deprecated" notice at the top of old Releases and point to the recommended version;
- Keep security fixes for at least the last two MINOR versions;
- If there are breaking changes, document migration steps in `Release_Notes.md` and the Release body.

## 7. Notifying users

After each official release:

1. Sync version information to the organization `community` repository or the official download page;
2. Notify subscribers via GitHub Watch → Releases;
3. Update the "Current release" section in this repository's README to the new version;
4. Record which chip families are involved, so the support team can answer compatibility questions quickly.
