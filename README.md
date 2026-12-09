# Tuya OS — Hybrid Native LVGL OS + On-Demand Cloud Browser for Tuya T5AI

Tuya OS turns the **Tuya T5AI** (`TUYA_T5AI_BOARD`, 3.5" `320×480` ILI9488 + GT1151) into a small computer:

- **The UI is LVGL Pro XML, not hand-written C.** `tuya_home_os_lvgl/` holds the 320×480 project: a vertical editorial clock home (iPhone-inspired, two swipe pages), 13 permanent app screens, an animated LED studio, and shared components. The editor exports deterministic `*_gen.c` with `Ctrl+E`.
- **The internet runs on demand in the cloud** — the Browser app wakes a headless Chromium on the bridge, streams `320×480` frames to the LCD, and returns to the native UI on Home.
- **One-command deploy.** `docker compose up -d --build` gives you the bridge, Chromium, AI proxy, news and the `/dashboard` control room with a healthcheck, persistent volume and sane defaults.


**Firmware status:** the SDK LVGL is upgraded to **9.6.0**, the Pro-exported C is wired into the firmware, `tos.py build` passes and v1.5.0 was flashed to the board (COM3 @ 921600). See `firmware/LVGL_9.6_UPGRADE.md`.

**Interactive documentation & architecture site (GitHub Pages):**
[https://namandhakad712.github.io/Tuya-OS/](https://namandhakad712.github.io/Tuya-OS/)

---

## Deploy in one command

```bash
cp .env.example .env      # optional: GROQ_API_KEY
docker compose up -d --build
```

- Dashboard: `http://localhost:7860/dashboard`
- Browser start page: `http://localhost:7860/browser`
- Health: `http://localhost:7860/health`
- Data (paintings, native snapshots) persists in the `tuya-data` volume.

The image is Node 22 + Chromium with `tini`, a healthcheck, log rotation and IST timezone. No external services are required.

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

Tuya Home OS v3 follows the **Quantized Editorial Hardware** design system (`DESIGN.md`): Obsidian/`#050507` surfaces, 1px hairlines, Cobalt/Coral/Emerald/Ochre accents, Bayer-dithered procedural art, and tactile press physics.

| # | Screen | Implementation |
| :-- | :--- | :--- |
| 1 | **Home** | Two-page tileview, halftone-wave hero clock, 16 app squircles, page dots, stats strip, jet dock |
| 2 | **Lock** | Full-bleed procedural wallpaper (wave/thermal/globe/paint), editorial clock, focus pill, Style switcher, tap-to-unlock |
| 3 | **Timer Suite** | Pomo / Timer / Clock / Watch segmented modes, 24-tile progress matrix, analog clock canvas, world clocks |
| 4 | **Calendar** | Month grid with today/selected states, per-day agenda persisted in `tal_kv` |
| 5 | **Browser** | Google/URL entry, quick sites, pinned Altare pages, Cloud Browser hand-off |
| 6 | **RF Radar** | Canvas sweep with real Wi-Fi + NimBLE blips, ALL/BLE/Wi-Fi filters, tap-to-inspect telemetry |
| 7 | **Bayer Paint** | Dither/Ink/Pixel brushes, editorial swatches, undo/clear, save to bridge, **Use as Lock BG** |
| 8 | **Settings** | Dark mode, accent ink, backlight, haptics, 12/24h, connectivity, PSRAM meter, provisioning |
| 9 | **Rabbit AI** | Animated spline visualizer, Groq text + Tuya Voice mic, action chips |
| 10 | **Calculator** | Braun-style 4×5 key matrix with real expression evaluation |
| 11 | **Notes** | List + editor, persisted in `tal_kv` |
| 12 | **News** | Hacker News feed from the bridge, reader + open-in-browser |
| 13 | **PCB LEDs** | Interactive board canvas with animated traces, D1 real LED, expansion channels flagged |
| 14 | **Dimmer** | Split-quantize curtain mapped to the real LCD backlight, Kelvin presets |
| 15 | **Climate** | Bayer thermal field + **real SoC temperature** (`tkl_adc_temperature_get`), target dial |
| 16 | **Energy** | Tile-globe system load view (no energy meter on this board — flagged honestly) |

> Hardware honesty: this T5-AI board exposes one onboard LED, LCD backlight, mic/speaker and RF radios. Screens that need sensors the board does not have (room temperature/humidity, mains energy, D2/D3/RGB LEDs) are labelled in-app instead of faking data.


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
