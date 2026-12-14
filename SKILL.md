# TailRemote local notes

This tree is a personal AGPL-3.0 copy of [LewisOrton/tailremote](https://github.com/LewisOrton/tailremote).
The `LICENSE` file and upstream copyright notices stay in place. Build and run it yourself.
Do not download host binaries from tailremote.com, dl.tailremote.com, or an upstream release.

The Windows host in this copy listens only on loopback and is meant to be reached through Tailscale Serve (HTTPS).
It does not auto-update, does not install a LocalSystem service, and does not open a direct LAN listener.

## Windows (x64)

Requirements: Windows 10/11 x64, CMake 3.24+, Visual Studio 2022 C++ build tools, Windows SDK, and Tailscale with HTTPS certificates enabled.

```powershell
.\windows\build.ps1 -Architecture x64
```

Run `TailRemote.exe` in the signed-in desktop session (not as a service). Open the HTTPS address shown in the panel from another device on the same tailnet.

Hardware encoding uses Windows Media Foundation. AMF is selected when the capture adapter exposes an AMD encoder. There is no CUDA path.

Virtual displays need the upstream Virtual Display Driver installed by hand. See `windows/README.md`.

## Linux checks

From the repository root, on Linux:

```bash
python3 scripts/minify-web.py --check
node --test tests/input.test.mjs tests/zoom.test.mjs tests/rtc-stats.test.mjs tests/touch.test.mjs tests/clipboard.test.mjs
python3 tests/web_smoke.py
./tailrtc/scripts/build_mbedtls_min.sh
cmake -S tailrtc -B build-tailrtc -DTAILRTC_BUILD_TESTS=ON -DTAILRTC_ENABLE_SANITIZERS=ON
cmake --build build-tailrtc --parallel
ctest --test-dir build-tailrtc --output-on-failure
```

The Linux host build uses the `linux/` CMake project. See `.github/workflows/ci-checks.yml`.
