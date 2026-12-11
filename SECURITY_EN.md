# Security policy

Possumic takes the security of the RS6x_7x mmWave SDK and its associated tools seriously.

## Supported versions

| Version | Status |
| --- | --- |
| V2.1.x | Currently supported; security issues are fixed on this branch first |
| V2.0.x and earlier | No routine security fixes; upgrade to the latest version |

## Reporting a security issue

Do not disclose security vulnerabilities through public Issues, Pull Requests or community channels. Submit them through the official contact methods on [possumic.com](https://www.possumic.com/), with `SECURITY: RS6x_7x mmWave SDK` in the title.

To help us process your report quickly, please include:

- Affected SDK version and tool version;
- Chip / module model;
- Vulnerability type, impact and reproduction steps;
- Possible fix suggestions;
- Your contact information.

We will assess the impact after confirming the issue and publish a note in the fixed release. For user safety, please do not disclose details publicly until a fix is released.

## Archive integrity

Every SDK release includes `SHA256SUMS`. Verify the hash after downloading and avoid archives from unknown sources. See [QUICK_START_EN.md](docs/QUICK_START_EN.md) for verification instructions.
