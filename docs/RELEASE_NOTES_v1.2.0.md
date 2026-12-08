## Tuya OS v1.2.0 — Speaker Audio Bridge, Living Orb AI, Sound & Accessibility Settings, and 16 KB TLS Fix

Compiled QIO firmware binary (`tuya_os_t5_QIO_1.0.0.bin`) for **TUYA_T5AI_BOARD** (`320×480` LCD), upgraded with full onboard speaker MP3 streaming, interactive Living Orb AI, Sound & Accessibility Settings, and Cloudflare Tunnel support.

---

### What's New in v1.2.0

#### T5 Speaker Audio Pipeline & Microphone AI Fixes (`tuya_app_main.c`, `tuya_os_ws.c`, `bridge.js`)
- **Live Web Audio -> T5 Speaker Bridge (`0x03` / `0x05` / `0x06` / `0x07`)**: Removed `--mute-audio`, routed headless Chromium through a virtual PulseAudio null sink (`tuya_sink` -> `ffmpeg`), and added a zero-bandwidth silence-gated MP3 streamer feeding `ai_audio_play_data` / `ai_audio_play_tts_stream` directly out of the T5 hardware speaker.
- **Speaker TTS & Harmonic Chimes (`/api/audio/speak`, `/api/audio/chime`)**: Orb AI replies, timer/Pomodoro alarms, and speaker tests synthesize MP3 audio (`espeak-ng` / `ffmpeg`) and play directly on the T5 speaker.
- **Volume & Mute Persistence**: Added `volume` (`0..100`) and `muted` controls synced across T5 KV flash, `/dashboard`, and Control Center (`ai_audio_player_set_vol`).
- **Tuya Mic Wakeup & Transcript Forwarding**: Updated `ai_wake` and long-press button handling to dispatch `ai_mode_handle_key(TDL_BUTTON_PRESS_SINGLE_CLICK, NULL)` cleanly, and wired `__ai_chat_event_cb` to stream `AI_USER_EVT_ASR_OK` / `ASR_EMPTY` / `TEXT_STREAM_*` events to `/api/ai/events`.

#### Interactive Orb AI, Sound & Accessibility Settings, & Full OS Feel (`tuya_os.html`, `dashboard.html`)
- **Living Orb AI Chat**: Replaced static sprite view with an animated plasma Orb responding to `idle`, `listening`, `thinking`, and `speaking`, with real-time chat bubbles, quick prompt pills, working **Mic**, direct **Type** keyboard button, Stop Audio, and automatic T5 speaker TTS.
- **Settings & Sound Panel**: Added scrollable Sound & Speaker controls (`Volume`, `Mute`, `Test Chime`, `Web Audio`, `UI Chimes`, `AI Voice`) plus **Accessibility** controls (**Text Size**: `Normal / Large / XL`; **Button Size**: `Std / Large / XL Touch`) synced live with `/dashboard`.
- **Stylish Duotone Icons & Extra Apps**: Added duotone layered squircle/dock icons, a full **Calculator (`view-calc`)**, and **Quick Notes (`view-notes`)** alongside Calendar, Wheel Timer, Pomodoro, Phone Browser (Google), RF Radar, Paint, Photos, and News.

#### Connectivity & TLS
- **16 KB mbedTLS Record Support**: Raised `CONFIG_ENABLE_MBEDTLS_SSL_MAX_CONTENT_LEN=16384` in `firmware/app_default.config` for Cloudflare Tunnel (`wrestling-frequently-describing-curtis.trycloudflare.com`, migration `tuyaos_mig_v3`) and standard TLS reverse proxies.

---

### Firmware Binary Verification

| File | Size | SHA-256 |
| --- | --- | --- |
| `tuya_os_t5_QIO_1.0.0.bin` | `3,412,064` bytes (`3.3 MiB`) | `3968FE2D4CB0486D2D6DE11F4E63D0060E917155C86023B99E12A389220EA81E` |

---

### Flashing Instructions (`COMx` over USB)

1. Download `tuya_os_t5_QIO_1.0.0.bin` from this release.
2. Identify the lowest-interface serial port (`usbInterface: 0`, e.g. `COM3` or `/dev/ttyACM0`) with `tyutool_cli list-ports --json`.
3. Flash firmware (`-b 921600` default):

```bash
tyutool_cli --plain write -d t5 -p COM3 -f tuya_os_t5_QIO_1.0.0.bin
```
