# Tuya OS — Hybrid Native LVGL OS + On-Demand Cloud Browser for Tuya T5AI

Tuya OS turns the **Tuya T5AI** (`TUYA_T5AI_BOARD`, 3.5" `320×480` ILI9488 + GT1151) into a pocket computer:

- **Everything local runs natively in C / LVGL v9** — home screen, clock, timer suite, calendar, calculator, notes, paint, RF radar, settings and Orb AI. Instant touch response, 45–60 FPS, and **zero bridge traffic** (0 KB/s, 0 FPS) while you stay in native apps.
- **The internet runs on demand in the cloud** — tapping Browser / a saved bookmark wakes a headless Chromium on the Altare VPS, streams `320×480` frames to the LCD, and returns to the native OS when you tap **Home** or double-click the board button.

**Interactive documentation & architecture site (GitHub Pages):**
[https://namandhakad712.github.io/Tuya-OS/](https://namandhakad712.github.io/Tuya-OS/)

---

## Architecture

```text
┌─────────────────────────── Tuya T5AI (BK7258, 8 MB PSRAM) ───────────────────────────┐
│  Native LVGL v9 OS (60 FPS)                     Cloud Browser mode (on demand)       │
│  ├─ Home tiles + dock + status pill             ├─ 0x04 RLE RGB565 dirty rects       │
│  ├─ Timer / Pomodoro / Clock                    ├─ 0x01 / 0x02 JPEG fallback          │
│  ├─ Calendar + reminders (tal_kv)               ├─ Touch relay (touch_start/move/end) │
│  ├─ Calculator / Notes / Paint (PSRAM canvas)   └─ DMA2D direct LCD flush             │
│  ├─ RF Radar (Wi-Fi scan + NimBLE)                                                    │
│  ├─ Orb AI (Tuya Voice + Groq over WS)                                                │
│  └─ Settings: sound, brightness, LED, fonts, 12h/24h, theme                           │
└───────────────────────────────────┬───────────────────────────────────────────────────┘
                                    │ one persistent WSS connection (JSON control + binary frames)
┌───────────────────────────────────▼───────────────────────────────────────────────────┐
│ Altare VPS — bridge.js (Node 22, pm2)                                                  │
│  ├─ Playwright Chromium (CDP screencast) only while Browser mode is open               │
│  ├─ sharp → RGB565 RLE diff encoder, rotation, dirty rects                             │
│  ├─ PulseAudio → MP3 → T5 speaker (web audio, TTS replies, chimes)                     │
│  └─ Groq chat, HN news, shortcuts, drawings, /dashboard, /sim, /mirror                 │
└────────────────────────────────────────────────────────────────────────────────────────┘
```

### WebSocket protocol (T5 ⇄ bridge)

| Direction | Message | Purpose |
| :--- | :--- | :--- |
| T5 → bridge | `hello` | IP, heap, PSRAM, LED/volume/mute, decode telemetry |
| T5 → bridge | `browser_open` `{url,width,height}` | Enter Cloud Browser and load a page |
| T5 → bridge | `browser_close` | Exit back to the Native LVGL OS |
| T5 → bridge | `groq_req` `{prompt}` / `news_req` / `chime_req` `{kind}` | Cloud AI, news feed, chime |
| T5 → bridge | `paint_begin` / `paint_chunk` / `paint_end` | Chunked RGB565 paint upload → PNG in `drawings/` |
| T5 → bridge | `os_setting` `{key,value}` | Volume, mute, brightness, LED, theme, font/button scale |
| bridge → T5 | `os_sync` | Epoch + timezone offset, 12h/24h, theme, font scale, shortcuts |
| bridge → T5 | `groq_resp` / `news_resp` / `exit_browser` / `open_browser` | AI reply, news items, mode switch |
| bridge → T5 | binary `0x01` JPEG, `0x02` dirty JPEG, `0x04` RLE RGB565, `0x03/0x05/0x06/0x07` MP3 audio | Display + speaker |

The bridge only produces screencast frames when `t5BrowserMode` is true (or `/sim` is watching), so the native OS costs **0 FPS / 0 KB/s** on the tunnel.

---

## Native apps

| App | Implementation |
| :--- | :--- |
| **Home** | Two-page `lv_tileview`, hero clock card, duotone app grid, dock, page dots, status pill |
| **Timer** | iPhone-style `lv_roller` HH:MM:SS + presets, Pomodoro `lv_arc` (25/5/15 min), live countdown bar, T5 chime |
| **Calendar** | `lv_calendar` month view + per-day reminder stored in `tal_kv` |
| **RF Radar** | Canvas radar sweep plotting Wi-Fi APs (`tal_wifi_all_ap_scan`) and BLE devices (NimBLE observer) |
| **Orb AI** | Animated orb states (idle/listening/thinking/speaking), Mic (`ai_mode_handle_key`), Type keyboard, Tuya Voice **or** Groq over WS, auto-spoken replies |
| **Calculator / Notes** | `lv_btnmatrix` calculator, persistent notes in `tal_kv` |
| **Paint Studio** | PSRAM `lv_canvas`, color swatches, brush sizes, Clear, Save → chunked WS upload → PNG on the bridge |
| **News** | Hacker News cards fetched over WS, tap opens the story in the Cloud Browser |
| **Browser** | Search bar + quick sites (Google, Wikipedia, HN, GitHub) + saved shortcuts → Cloud Browser |
| **Settings** | Theme, 12h/24h, volume/mute, speaker test, brightness, LED, font scale, button scale, Wi-Fi scan/join, bridge URL |

---

## Project structure

```text
tuya-os/
├── firmware/
│   ├── include/                 # tuya_os_native_ui.h, tuya_os_display.h, tuya_os_ws.h, tuya_os_ble.h
│   ├── src/
│   │   ├── tuya_app_main.c      # boot, Wi-Fi, AI voice, bridge commands, paint upload, status timer
│   │   ├── tuya_os_native_ui.c  # LVGL OS shell: home, settings, setup, browser launcher, sync
│   │   ├── tuya_os_native_apps.c# timer, calendar, radar, orb AI, calc, notes, paint, news
│   │   ├── tuya_os_display.c    # LVGL/DMA2D framebuffers, RLE/JPEG decode, browser-mode switch
│   │   └── tuya_os_ws.c         # WSS client (mbedTLS), framing, audio + frame routing
│   └── app_default.config       # fonts, AI, board, TLS record size
├── bridge/
│   ├── bridge.js                # Playwright CDP, sharp RLE, Groq/news/audio, native-mode protocol
│   ├── auto-update.sh           # pm2 git poller (origin/main → reset + restart)
│   └── package.json
├── web/
│   ├── dashboard.html           # Control panel, health, stream tuning, native/browser mode
│   ├── tuya_os.html             # Web UI used inside Cloud Browser mode / /sim
│   └── preview.html
└── docs/                        # GitHub Pages site + release notes
```

---

## Hardware controls

- **Single click** — Native OS: go Home. Cloud Browser: rotate `0° → 90° → 180° → 270°`.
- **Double click** — Exit Cloud Browser back to the Native LVGL OS home.
- **Long press** — Wake the Tuya Voice AI (also opens the Orb AI app).

---

## Quick start

### 1. Bridge

```bash
cd bridge
npm install
cp .env.example .env      # add GROQ_API_KEY
node bridge.js
```

- Dashboard: `http://localhost:8765/dashboard`
- Simulator: `http://localhost:8765/sim`
- Mirror: `http://localhost:8765/mirror`
- T5 WS URL: `ws://<lan-ip>:8765/ws`

### 2. Auto-update on the VPS (`pm2`)

```bash
pm2 start /root/tuya-os/bridge/bridge.js --name tuya-os-bridge
chmod +x /root/tuya-os/bridge/auto-update.sh
pm2 start /root/tuya-os/bridge/auto-update.sh --name tuya-os-autoupdate --interpreter bash
pm2 save --force
```

### 3. Firmware

```bash
cd firmware
tos.py check
tos.py build
tyutool_cli write -d T5 -p COM3 -b 921600 -f dist/tuya_os_t5_1.0.0/tuya_os_t5_QIO_1.0.0.bin
```

Serial CLI on `COM3` (115200): `status`, `wifi <ssid> [pass]`, `bridge <wss-url>`, `ai_text <msg>`.

---

## Release notes

- `docs/RELEASE_NOTES_v1.3.0.md` — Hybrid Native LVGL OS + On-Demand Cloud Browser (current)
- `docs/RELEASE_NOTES_v1.2.0.md` — Speaker audio bridge, Living Orb AI, sound & accessibility
- `docs/RELEASE_NOTES_v1.1.0.md` — Initial web-stream OS
