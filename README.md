# NEON CITY ROLE PLAY (`NCRP`) — Android Launcher

Custom Android Launcher APK (**ARM32 & ARM64**) for **NEON CITY ROLE PLAY** (`15.235.128.112:7019`), based on [`vinterely/samp-android-launcher-32-64bit`](https://github.com/vinterely/samp-android-launcher-32-64bit) (Apache-2.0) with a two-way **open.mp WebView (CEF-style) Custom UI bridge**.

## Direct Download
- **[Download NCRP-v1.0.0-APK.zip (41 MB — APK inside ZIP)](https://github.com/gtgtt6032-prog/ncrp-launcher/raw/main/NCRP-v1.0.0-APK.zip)**
- **[Download NCRP-v1.0.0-arm32-arm64.apk (61 MB — Direct APK)](https://github.com/gtgtt6032-prog/ncrp-launcher/raw/main/NCRP-v1.0.0-arm32-arm64.apk)**
- **[Download NCRP-Server-Files.zip](https://github.com/gtgtt6032-prog/ncrp-launcher/raw/main/NCRP-Server-Files.zip)** (`custom_ui.inc`, `example_ui.pwn`, `manifest.example.json`, `CUSTOMIZE_AND_BUILD.md`)

## Details
- **App Name:** `NCRP` (`com.ncrp.app`)
- **Version:** `NCRP-1.0.0` (versionCode `1`, Android 8.0+ / API 26–34)
- **Architectures:** `arm64-v8a` & `armeabi-v7a`
- **Server:** `15.235.128.112:7019`
- **Game Data Path:** `/storage/emulated/0/NCRPMobile/`

## Quick Setup
1. **Android:** Download `NCRP-v1.0.0-APK.zip`, extract it with ZArchiver / Files, install `NCRP-v1.0.0-arm32-arm64.apk`, grant storage permission, and place your GTA: SA / custom skin & car modpack inside `/storage/emulated/0/NCRPMobile/`.
2. **open.mp Server:** Ensure **Pawn.RakNet** (open.mp compatible build) is installed, copy `server-omp/custom_ui.inc` to `qawno/include/`, and load `server-omp/example_ui.pwn` as a filterscript.
3. **Test Commands:** `/loginui`, `/barber`, `/cars`, `/notify`, `/closeui`.
