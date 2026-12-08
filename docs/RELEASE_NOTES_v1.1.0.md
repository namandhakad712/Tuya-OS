## Tuya OS v1.1.0 — Tuya T5AI Cloud Display, Responsive Phone UI & Control Dashboard

Compiled QIO firmware binary (`tuya_os_t5_QIO_1.0.0.bin`) for **TUYA_T5AI_BOARD** (`320×480` LCD), paired with the Node/Playwright-Core stream bridge and control dashboard.

---

### What's New in v1.1.0

#### Embedded Firmware (`TUYA_T5AI_BOARD`)
- **Hybrid DMA2D / RLE + JPEG Display Pipeline**: Dirty-rectangle RGB565 RLE tile streaming (`0x02`) and JPEG decoding (`0x01`) over WebSockets, with fixed `tal_dma2d_memcpy` `BusFault` handling and responsive touch sampling.
- **Physical User Button (`BUTTON_NAME`) Controls**:
  - **Single Click**: Rotate screen orientation (`0° -> 90° -> 180° -> 270°`) across bridge rendering and touch coordinate mapping.
  - **Double Click**: Return directly to Tuya OS Home (`home_button`).
  - **Long Press**: Wake Tuya Voice AI (`ai_wake`).
- **Live NimBLE BLE & Wi-Fi Scanner**: Non-intrusive GAP observer scanning (`ble_gap_event_listener_register`) reporting nearby BLE device names, MACs, vendors, and RSSI alongside Wi-Fi AP scans (`rf_scan`).
- **Hardware LED Telemetry**: Bidirectional onboard LED toggle and live `ledOn` state telemetry synchronization.

#### Phone UI, Cloud Browser & Control Dashboard
- **Responsive Mobile Browser & Google Search**: Auto-scales external websites to mobile portrait (`390×585`) or landscape (`600×400`) with a mobile Safari user agent and smooth `mouse.wheel` + container touch scrolling.
- **Persistent Shadow DOM Navigation Bar**: Injects `< Back | Home | Type | Rotate` (`z-index: 2147483647`) across navigated pages and `/preview-doc`, including a direct text input pill.
- **Configurable Clock & Timezone Engine**: Switch between `12h (AM / PM)` and `24h` formats with IANA timezone selection (default `Asia/Kolkata`, `+05:30 IST`) synced from `/dashboard`.
- **Built-in Apps**:
  - **Calendar**: Monthly grid with date selection and persistent per-day reminders.
  - **Timer Suite**: Ambient clock, TomatoTimer-style Pomodoro (`25m / 5m / 15m` + `-1m / +1m`), and an iOS-style top-to-down 3-column scroll-wheel countdown timer.
  - **Paint Studio & Photos**: Smooth touch drawing canvas (`/api/drawings`) and live screen snapshots (`POST /api/photos/snap`).
  - **RF Radar, News, Voice AI & Shortcuts**: Live Wi-Fi + BLE radar visualizer, accessible ARIA/keyboard navigation (`Arrow`, `Enter`, `Escape`), and `/dashboard` remote keyboard + stream quality tuning.
- **Continuous Auto-Update (`pm2`)**: Includes `bridge/auto-update.sh` to poll `origin/main`, update dependencies, and restart `tuya-os-bridge` automatically on new commits.

---

### Firmware Binary Verification

| File | Size | SHA-256 |
| --- | --- | --- |
| `tuya_os_t5_QIO_1.0.0.bin` | `3,412,064` bytes (`3.3 MiB`) | `C9D6E920EF01F50BB13D38EF9DB729D7F022EF74960AF25139E9CCEFBFFDFFA1` |

---

### Flashing Instructions (`COMx` over USB)

1. Download `tuya_os_t5_QIO_1.0.0.bin` from this release.
2. Identify the lowest-interface serial port (`usbInterface: 0`) via `tyutool_cli list-ports --json`.
3. Flash at the default T5 baud rate (`921600`):

```bash
tyutool_cli --plain write -d t5 -p COM3 -b 921600 -f tuya_os_t5_QIO_1.0.0.bin
```
