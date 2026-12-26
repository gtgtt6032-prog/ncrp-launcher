# NEON CITY ROLE PLAY (`NCRP`) — Android Launcher

Custom Android Launcher APK (**ARM32 & ARM64**) for **NEON CITY ROLE PLAY** (`15.235.128.112:7019`), based on [`vinterely/samp-android-launcher-32-64bit`](https://github.com/vinterely/samp-android-launcher-32-64bit) (Apache-2.0) with a two-way **open.mp WebView (CEF-style) Custom UI bridge** and **live auto-downloader**.

## Latest Download (`v1.0.1`)
- **[Download NCRP-v1.0.1-APK.zip (41 MB — APK inside ZIP)](https://github.com/gtgtt6032-prog/ncrp-launcher/raw/main/NCRP-v1.0.1-APK.zip)**
- **[Download NCRP-Server-Files.zip](https://github.com/gtgtt6032-prog/ncrp-launcher/raw/main/NCRP-Server-Files.zip)** (`custom_ui.inc`, `example_ui.pwn`, `manifest.example.json`, `CUSTOMIZE_AND_BUILD.md`)
- **Live Manifest:** [`manifest.json`](https://raw.githubusercontent.com/gtgtt6032-prog/ncrp-launcher/main/manifest.json)

### What's Fixed in `v1.0.1`
- Wired `MANIFEST_URL` to your own GitHub repo's live `manifest.json` (update your modpack URL anytime without rebuilding the APK!).
- Fixed `DataDownloadActivity` so launch & **RETRY** fetch the live `manifest.json` instead of only reading cache.
- Enabled HTTP redirects (`setInstanceFollowRedirects(true)`) and 64-bit file sizes (`getContentLengthLong()`).
- Fixed download/settings/update screens from Persian RTL (`4-3-2-1`) to English LTR (`1-2-3-4`).

## How to Enable Automatic In-App Download
1. Upload your own GTA: SA 2.10 + custom skins/cars modpack ZIP (containing `anim/`, `data/`, `models/`, `texdb/`, `SAMP/`, `audio/`) to your VPS/CDN/web hosting (e.g. `https://your-host.com/files/ncrp_data.zip`).
2. Run:
   ```bash
   python3 make_manifest.py ncrp_data.zip https://your-host.com/files/
   ```
   Or edit [`manifest.json`](https://github.com/gtgtt6032-prog/ncrp-launcher/edit/main/manifest.json) directly on GitHub with your `baseUrl`, file `name`, `size`, and `sha256`.
3. Open **NCRP** on your phone and tap **RETRY** — it downloads, verifies, extracts into `/storage/emulated/0/NCRPMobile/`, and launches straight into `15.235.128.112:7019`!

## Manual Install Alternative (No Hosting Needed)
Place `anim`, `data`, `models`, `texdb`, `SAMP` (and `audio`) inside `/storage/emulated/0/NCRPMobile/` (or `/storage/emulated/0/GTA/`), then open **NCRP** and tap **PLAY**.
