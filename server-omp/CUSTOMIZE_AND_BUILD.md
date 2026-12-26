# Customizing Your open.mp Android Launcher & WebView UI

This repository is based on `vinterely/samp-android-launcher-32-64bit` (Apache-2.0) and extended with a **two-way WebView (CEF-style) Custom UI bridge** compatible with **open.mp + Pawn.RakNet**.

## 1. Current Server Config (NEON CITY ROLE PLAY / NCRP)
- **App Name:** `NCRP` (`com.ncrp.app`)
- **Server Name:** `NEON CITY ROLE PLAY`
- **Host / Port:** `15.235.128.112:7019`
- **Game Data Path:** `/storage/emulated/0/NCRPMobile/`

To update links or modpack URL later, edit:
- `app/src/main/java/com/glory/launcher/network/Links.java` (`MANIFEST_URL`, `SITE`, `FORUM`, `TELEGRAM_*`)
- `app/src/main/java/com/glory/launcher/api/API.java`
- `app/src/main/java/com/glory/Config.java`
- `app/src/main/res/values/strings.xml` (`app_name`)
- `settings.ini` and `app/src/main/assets/settings.ini` (`host`, `port`, `name`)
- `app/build.gradle` (`applicationId`, `versionCode`, `versionName`)

## 2. Host Your Custom Skins & Cars Modpack
1. Zip your custom mobile game pack (e.g., `modpack_v1.zip` containing `texdb/gta3.img`, custom `.dff`/`.txd` textures, `SAMP/settings.ini`, etc.).
2. Compute its SHA-256 hash (`sha256sum modpack_v1.zip`) and exact byte size.
3. Upload the archive and `manifest.json` (copy `server-omp/manifest.example.json`) to your VPS/CDN.
4. Set `MANIFEST_URL` in `Links.java`.

## 3. Add the Custom UI Bridge to Your open.mp Server
1. Ensure **Pawn.RakNet** (open.mp compatible build) is installed on your open.mp server.
2. Copy `server-omp/custom_ui.inc` into your server's `qawno/include/` folder (or `pawno/include/`).
3. Add to your gamemode or filterscript (see `server-omp/example_ui.pwn`):
   ```pawn
   #include <open.mp>
   #include <Pawn.RakNet>
   #include "custom_ui.inc"
   ```
4. Available functions:
   - `UI_IsPlayerSupported(playerid)`
   - `UI_Open(playerid, "local://index.html", true)` — `true` = modal (captures touch/keyboard), `false` = click-through overlay
   - `UI_Close(playerid)`
   - `UI_Emit(playerid, "event_name", "{\"key\":\"value\"}")`
   - `UI_Exec(playerid, "console.log('hi')")`
   - `UI_Notify(playerid, "Hello!", "success", 3500)`
5. Available callbacks:
   - `OnPlayerCustomUIReady(playerid, protocolVersion)`
   - `OnPlayerCustomUIEvent(playerid, const event[], const payload[])`

## 4. Customize In-Game UI Screens (HTML/CSS/JS)
- Edit `app/src/main/assets/ui/index.html` for bundled offline UI (`local://index.html`), OR
- Host your own HTML/CSS/JS on HTTPS and call `UI_Open(playerid, "https://your-server.com/ui/", true)` so you can update UI screens live without rebuilding the APK!

## 5. Build the Android APK
```bash
./gradlew assembleVer_releaseRelease
```
Output APK:
`app/build/outputs/apk/ver_release/release/mobile-game-release.apk`
