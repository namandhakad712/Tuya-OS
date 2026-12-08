# Tuya OS — Tuya T5AI Cloud Display, Phone UI & Live Stream Bridge

Interactive `320×480` smart display OS and Playwright-powered cloud browser bridge for the **Tuya T5AI** (`TUYA_T5AI_BOARD`), pairing DMA2D-accelerated RLE/JPEG streaming and NimBLE/Wi-Fi telemetry with a responsive mobile-grade web desktop and live control dashboard.

**Interactive Documentation & Architecture Site (GitHub Pages):**
[https://namandhakad712.github.io/Tuya-OS/](https://namandhakad712.github.io/Tuya-OS/) — covers the visual dataflow diagram, MCU vs bridge split, button controls, and beginner FAQ (`docs/index.html`).

---

## Interface & Dashboard Previews

### Live Stream, Health & Control Dashboard (`/dashboard`)

![Tuya OS Live Control Dashboard](docs/screenshots/dashboard.png)

### Tuya OS Mobile Screens (`320×480` Portrait & `480×320` Landscape)

| Home (`12h/24h` + `IST`) | Calendar & Reminders | iPhone Wheel Timer | TomatoTimer Pomodoro |
| :---: | :---: | :---: | :---: |
| ![Home Screen](docs/screenshots/os_home.png) | ![Calendar App](docs/screenshots/os_calendar.png) | ![Wheel Timer](docs/screenshots/os_timer_wheel.png) | ![Pomodoro Timer](docs/screenshots/os_pomodoro.png) |

| Phone Browser Launcher | Mobile Google (`390×585` + Pill) | Live Wi-Fi & BLE RF Radar | Hardware-Rotated Landscape |
| :---: | :---: | :---: | :---: |
| ![Browser Launcher](docs/screenshots/os_browser_launcher.png) | ![Google Mobile Viewport](docs/screenshots/google_mobile.png) | ![RF Radar](docs/screenshots/os_rf_radar.png) | ![Landscape Orientation](docs/screenshots/os_landscape.png) |

---

## Key Capabilities

### 1. Adaptive Cloud Browser & Permanent Overlay
- **Responsive Viewport Auto-Scaling**: External sites launch in a mobile `390×585` portrait viewport (`600×400` in landscape) with a mobile Safari user agent so web apps, docs, and Google Search fit cleanly on the T5 screen.
- **Persistent Shadow DOM Overlay**: Injects a tamper-resistant `< Back | Home | Type | Rotate` bar (`z-index: 2147483647`) onto every navigated page and `/preview-doc`, including a direct inline text-entry bar and remote keyboard typing via `/api/type`.
- **Smooth Touch Scrolling & Orientation**: Translates touch drags into Playwright `mouse.wheel` + scrollable-container offsets, while supporting `0° / 90° / 180° / 270°` rotation across both the bridge output and touch coordinate inverse mapping.

### 2. Built-in Phone Apps & Accessibility
- **Clock & Timezone Engine**: Configurable `12h (AM/PM)` or `24h` format and IANA timezone selection (default `Asia/Kolkata`, `+05:30 IST`), synced between `/dashboard`, `/api/stream/config`, and all OS views.
- **Timer Suite**: Ambient clock view, TomatoTimers-inspired Pomodoro ring (`25m / 5m / 15m` + `-1m / +1m`), and an iOS-style top-to-bottom 3-column scroll-wheel countdown (`Hours / Minutes / Seconds` + quick presets).
- **Calendar (`view-calendar`)**: Monthly calendar grid with date selection and persistent per-day local reminders.
- **Phone Browser (`view-browser`)**: Built-in Google search bar, viewport-fit selector (`Auto / Mobile / Wide`), and quick-launch tiles.
- **RF Radar (`view-radar`)**: Real-time Wi-Fi AP and NimBLE BLE beacon radar (`rssi` + estimated distance), plus hardware Wi-Fi join controls.
- **Paint Studio & Photos**: Touch-smooth HTML5 canvas synced to `/api/drawings` alongside live screen snapshots (`POST /api/photos/snap`).
- **Accessibility**: Full `aria-label`, `role`, `tabindex`, `:focus-visible` focus rings, and keyboard navigation (`Arrow` keys, `Enter`, `Escape`).

### 3. Hardware Integration (`TUYA_T5AI_BOARD`)
- **Physical User Button (`BUTTON_NAME`)**:
  - **Single Click**: Cycle hardware/bridge display orientation (`0° -> 90° -> 180° -> 270°`).
  - **Double Click**: Return immediately to Tuya OS Home (`home_button`).
  - **Long Press**: Wake Tuya Voice AI (`ai_wake`).
- **Display & Streaming Pipeline**: Hybrid lossless RGB565 RLE tile + JPEG streaming over WebSockets (`0x02` dirty-rect RLE / `0x01` JPEG), `tal_dma2d_memcpy` acceleration, onboard LED state telemetry (`ledOn`), and live RSSI/Heap/PSRAM reporting.

---

## Project Structure

```text
tuya-os/
├── firmware/                  # TuyaOpen T5AI embedded C firmware (BLE, DMA2D, WS, Button)
│   ├── include/               # tuya_os_ws.h, tuya_os_ble.h, tuya_os_display.h
│   ├── src/                   # tuya_app_main.c, tuya_os_display.c, tuya_os_ws.c, tuya_os_ble.c
│   └── CMakeLists.txt
├── bridge/                    # Node.js Express + WebSocket + Playwright-Core bridge
│   ├── bridge.js              # CDP screencast, Shadow DOM overlay, /api/* endpoints
│   ├── auto-update.sh         # pm2 continuous deployment watcher for origin/main
│   └── package.json
├── web/
│   ├── tuya_os.html           # 320x480 / 480x320 responsive OS interface
│   ├── dashboard.html         # Desktop health, stream tuning, timezone, clock & browser dashboard
│   ├── preview.html           # Document/article reader
│   └── simulator.html         # Standalone /sim test surface
└── docs/screenshots/          # Captured live UI and dashboard screenshots
```

---

## Quick Start

### 1. Run the Bridge (`bridge/`)

```bash
cd bridge
npm install
node bridge.js
```

Open:
- **Control Dashboard**: `http://localhost:8765/dashboard`
- **Tuya OS UI**: `http://localhost:8765/tuya_os.html`
- **Phone Simulator**: `http://localhost:8765/sim`
- **Screen Mirror**: `http://localhost:8765/mirror`

### 2. Enable Auto-Update Deployment (`pm2`)

To automatically pull and redeploy when new commits land on `origin/main`:

```bash
chmod +x /root/tuya-os/bridge/auto-update.sh
pm2 start /root/tuya-os/bridge/bridge.js --name tuya-os-bridge
pm2 start /root/tuya-os/bridge/auto-update.sh --name tuya-os-autoupdate --interpreter bash
pm2 save --force
```

`auto-update.sh` polls `origin/main` every 20s, runs `git reset --hard origin/main` on new commits, installs production npm dependencies when `bridge/package.json` changes, and restarts `tuya-os-bridge`.

### 3. Build or Flash Firmware (`firmware/`)

Build from source using TuyaOpen:

```bash
cd firmware
tos.py check
tos.py build
```

Flash a compiled QIO binary (`tuya_os_t5_QIO_1.0.0.bin` from **GitHub Releases**) over USB serial at `921600` baud:

```bash
tyutool_cli write -d T5 -p COMx -b 921600 -f tuya_os_t5_QIO_1.0.0.bin
```
