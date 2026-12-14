# Security Policy

## Security Model

TailRemote is designed around peer-to-peer, end-to-end encrypted remote access:

- **Tailscale mode**: All signaling and media run over your private Tailscale WireGuard tailnet via Tailscale Serve HTTPS (`7443`) and WebRTC DTLS/SRTP, with no third-party relay servers and no TailRemote account. The Windows host in this tree listens on loopback only. Its UDP media socket accepts tailnet addresses and rejects other sources.
- **LAN / VPN direct mode and Remote Unlock** are not part of this Windows build. The host is not installed as a LocalSystem service and does not answer the secure desktop or UAC.

## Release Integrity & Privacy

- This private tree builds its own unsigned Windows artifacts from source in GitHub Actions. It does not use an external signing service or a borrowed Authenticode certificate. Upstream release signatures are not used.
- TailRemote collects zero telemetry, analytics, or user data. All video, audio, and input stays peer-to-peer on your own network.

## Supported Versions

Security fixes are released for the latest version of TailRemote.

| Version | Supported |
| :--- | :--- |
| Latest release | Yes |
| Older releases | No (please update to the latest release) |

## Reporting a Vulnerability

**Please do not report security vulnerabilities through public GitHub issues.**

Instead, use **[GitHub Private Vulnerability Reporting (Security Advisories)](https://github.com/LewisOrton/tailremote/security/advisories/new)** to send a private report directly to Lewis Orton.

Please include:
- A clear description of the vulnerability and potential impact
- Steps to reproduce or a minimal proof of concept
- Affected platform (macOS, Windows, Linux / Omarchy, or Web viewer) and TailRemote version

I aim to acknowledge reports within 48 hours and coordinate a fix before public disclosure.
