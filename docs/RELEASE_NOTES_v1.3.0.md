# Tuya OS v1.3.0 — Hybrid Native LVGL OS + On-Demand Cloud Browser

## What changed

Tuya OS no longer streams a website to the T5 all the time. The whole interface now runs **natively in C / LVGL v9**, and the Altare cloud browser is launched **only when you open a website**.

### Native LVGL OS (offline, instant)
- Two-page tileview home with hero clock card, app grid, dock, page dots and a live status pill.
- Timer suite (`lv_roller` HH:MM:SS + presets, Pomodoro `lv_arc`, ambient clock) with T5 speaker chimes.
- Calendar with per-day reminders, calculator, persistent quick notes.
- RF Radar plotting real Wi-Fi APs and NimBLE BLE devices on a canvas sweep.
- Orb AI: animated states, Mic button driving Tuya Voice AI, Type keyboard, Groq replies over the bridge WebSocket, auto-spoken answers.
- Paint Studio on a PSRAM canvas with Clear/Save (uploads to the bridge as PNG).
- News reader (Hacker News) with tap-to-open in the Cloud Browser.
- Settings: theme, 12h/24h, volume/mute, speaker test, brightness, LED, font scale, button scale, Wi-Fi scan/join, bridge URL.
- Physical button: single = Home (native) / rotate (browser), double = exit browser, long press = voice AI.

### On-Demand Cloud Browser
- T5 sends `browser_open {url,width,height}`; the bridge loads the page in headless Chromium, starts CDP screencast, and streams `0x04` RLE RGB565 dirty rects (JPEG fallback) to the LCD.
- Home overlay pill, physical double-click, or the dashboard's **Native OS Home** button returns to the native OS and stops the screencast.
- While in native mode the bridge produces **0 FPS / 0 KB/s**, so the tunnel is completely idle.

### Bridge
- New native-mode WS protocol: `os_sync`, `groq_req/resp`, `news_req/resp`, `chime_req`, `paint_begin/chunk/end`, `os_setting`, `open_browser` / `exit_browser`.
- `os_sync` pushes epoch + timezone offset (default `Asia/Kolkata`, `+05:30`), 12h/24h, theme, font/button scale and saved shortcuts to the board.
- Screencast is started/stopped on demand (`t5BrowserMode`, `/sim` viewers).
- Dashboard shows `NATIVE LVGL` vs `CLOUD BROWSER`, and its URL loader now wakes the browser on the T5.

## Verified

- `tos.py build` → `BUILD SUCCESS` (fonts 12/14/16/18/20/24/28/32/36 enabled).
- Flashed to `TUYA_T5AI_BOARD` over `COM3` @ `921600` → `Flash OK 72.1s`.
- Boot log: display init + DMA2D OK, native UI init OK, WSS connected to `wss://…trycloudflare.com/ws`, clock synced from `os_sync` (12-08 16:21 IST), heap ≈123 KB, PSRAM free ≈5.29 MB.
- Bridge: `/api/load-url` → `t5BrowserMode=true`, screencast true, T5 RX/DEC 3 FPS, `0x04` RLE, `hwDec=true`, decode 9 ms; `/api/home` → native mode, screencast stopped.
- Groq chat and Hacker News verified through the public tunnel.

## Binary

- `tuya_os_t5_QIO_1.0.0.bin` — flash with `tyutool_cli write -d T5 -p COM3 -b 921600 -f <bin>`.
