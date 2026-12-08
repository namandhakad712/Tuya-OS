## Tuya OS v1.2.0 — 16 KB TLS Record Fix, Unlimited Cloudflare Tunnel & Cloud Phone UI

Compiled QIO firmware binary (`tuya_os_t5_QIO_1.0.0.bin`) for **TUYA_T5AI_BOARD** (`320×480` LCD), updated for full RFC-compliant 16 KB TLS record support and unlimited-bandwidth WebSocket streaming.

---

### What's New in v1.2.0

- **RFC-Standard 16 KB mbedTLS Record Support**: Raised `CONFIG_ENABLE_MBEDTLS_SSL_MAX_CONTENT_LEN` from `4096` to `16384` in `firmware/app_default.config` so the T5AI connects reliably through Cloudflare Tunnel (`trycloudflare.com`) and standard TLS reverse proxies without `MBEDTLS_ERR_SSL_INVALID_RECORD` drops.
- **Unlimited-Bandwidth Cloudflare Tunnel Default (`tuyaos_mig_v3`)**: Migrates default bridge host from bandwidth-capped ngrok (`napped-selection-elf.ngrok-free.dev`) to `wrestling-frequently-describing-curtis.trycloudflare.com` (443 TLS `/ws`), with expanded `1024`-byte HTTP Upgrade handshake parsing and diagnostic error logging in `tuya_os_ws.c`.
- **Dashboard Bridge Placeholder Updated**: Updated default WS placeholder in `web/dashboard.html` to match the Cloudflare tunnel endpoint.

---

### Full Feature Set Included in This Firmware

#### Embedded Hardware (`TUYA_T5AI_BOARD`)
- **Hybrid DMA2D / RLE + JPEG Display Pipeline**: Dirty-rectangle RGB565 RLE tile streaming (`0x02`/`0x04`) and JPEG frame decoding (`0x01`) over WebSockets.
- **Physical User Button (`BUTTON_NAME`) Controls**:
  - **Single Click**: Rotate screen orientation (`0° -> 90° -> 180° -> 270°`) across bridge rendering and touch coordinate inverse mapping.
  - **Double Click**: Return directly to Tuya OS Home (`home_button`).
  - **Long Press**: Wake Tuya Voice AI (`ai_wake`).
- **Live NimBLE BLE & Wi-Fi Scanner**: Non-intrusive GAP observer scanning reporting nearby BLE names, MACs, vendors, and RSSI alongside Wi-Fi AP scans (`rf_scan`).
- **Onboard LED Telemetry**: Bidirectional LED toggle and live `ledOn` sync.

#### Cloud Browser, Phone OS & Live Dashboard (`/dashboard`)
- **Responsive Mobile Browser & Google Search**: Auto-fits external sites (`390×585` portrait / `600×400` landscape) with touch-wheel scrolling and a permanent Shadow DOM navigation bar (`< Back | Home | Type | Rotate`).
- **Configurable Clock & Timezone**: Toggle `12h (AM / PM)` / `24h` and IANA timezone (default `Asia/Kolkata`, `+05:30 IST`) directly from `/dashboard`.
- **Built-in Phone Apps**: Ambient Clock, Pomodoro ring, iOS-style 3-column scroll-wheel Timer, Calendar with persistent per-day notes, RF Radar, Paint Studio (`/api/drawings`), Photos snapshots (`/api/photos/snap`), News, and accessible ARIA/keyboard navigation.
- **Continuous Auto-Update (`pm2`)**: `bridge/auto-update.sh` polls `origin/main` every `20s`, updates production dependencies if needed, and restarts `tuya-os-bridge`.

---

### Firmware Binary Verification

| File | Size | SHA-256 |
| --- | --- | --- |
| `tuya_os_t5_QIO_1.0.0.bin` | `3,412,064` bytes (`3.3 MiB`) | `C97D4434DD5ADF49CEC53F479FBFA3364C8EFD565544AC0AD09232D71644CBBF` |

---

### Flashing Instructions (`COMx` over USB)

1. Download `tuya_os_t5_QIO_1.0.0.bin` from this release.
2. Identify the lowest-interface serial port (`usbInterface: 0`, e.g. `COM3` or `/dev/ttyACM0`) with `tyutool_cli list-ports --json`.
3. Flash firmware (`-b 921600` default; use `-b 460800` if your USB cable drops packets):

```bash
tyutool_cli --plain write -d t5 -p COM3 -f tuya_os_t5_QIO_1.0.0.bin
```
