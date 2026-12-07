# Tuya OS — Zero-Reflash Bridge OS + Hybrid Tuya AI (`T5-AI Board 3.5" LCD`)

Always-online wireless display OS for the **Tuya T5-AI Board** (`320×480` `ILI9488` RGB565 + `GT1151` capacitive touch + dual mics + speaker + AEC).

- **Zero Reflashing**: Flash `firmware/` once; stream any web UI (`web/tuya_os.html`, live URLs, `/mirror` screen mirror, or `640×960` Windows Fit VPS desktops) over `ws://` or `wss://`.
- **On-Screen Touch Wi-Fi & Bridge Setup**: Built-in LVGL Wi-Fi scanner + touch keyboard right on the 3.5" LCD (saved in `tal_kv` flash).
- **Hybrid AI (No OpenRouter)**: **Groq** (`llama-3.3-70b-versatile`, `llama-3.1-8b-instant`, `gpt-oss-120b`, `qwen3-32b`) in the Bridge UI + **Native Tuya AI Voice** (`ai_chat_init`) on the T5 dual mics & speaker.
- **Persistent URL Shortcuts**: Save any URL with `320×480` or `640×960` scale to `shortcuts.json` + `localStorage`.

---

## Repository Structure

```text
tuya-os/
├── bridge/
│   ├── bridge.js          # Express + Playwright CDP 320x480/640x960 screencast + WS + /mirror + Groq proxy
│   ├── setup-ubuntu.sh    # Production setup for Ubuntu 24.04 / 26.04 LTS (root)
│   ├── package.json
│   └── .env.example
├── firmware/
│   ├── app_default.config # TUYA_T5AI_BOARD + 3.5" LCD (ILI9488 + GT1151) + LVGL + AI
│   ├── include/
│   └── src/               # LVGL Wi-Fi/Bridge UI, JPEG->RGB565 renderer, ws/wss transporter, Tuya AI
├── web/
│   └── tuya_os.html       # Halftone Editorial 320x480 Touch OS UI
├── Dockerfile             # Optional container image (Node 22 + Chromium)
└── README.md
```

---

## 1. Deploy Bridge on Ubuntu 24.04 / 26.04 LTS (Altare / VPS with `root`)

```bash
git clone <YOUR_PUBLIC_REPO_URL> tuya-os
cd tuya-os/bridge
PORT=8765 bash setup-ubuntu.sh
```

> Replace `PORT=8765` with your allocated Altare/VPS TCP port if different.

Add your Groq API key (`https://console.groq.com/keys`):
```bash
nano .env
# Set GROQ_API_KEY=gsk_...
pm2 restart tuya-os-bridge
```

Endpoints once running:
- **Desktop Simulator**: `http://<SERVER_IP>:<PORT>/sim`
- **Live Screen Mirror Broadcaster**: `http://<SERVER_IP>:<PORT>/mirror`
- **T5 Hardware WebSocket**: `ws://<SERVER_IP>:<PORT>/ws` *(or `wss://<DOMAIN>/ws` behind TLS)*

---

## 2. Deploy via Docker (Optional)

Build context is the repository root (`tuya-os/`):

```bash
docker build -t tuya-os-bridge .
docker run -d --name tuya-os-bridge -p 7860:7860 -e GROQ_API_KEY=gsk_... tuya-os-bridge
```

---

## 3. Build & Flash T5-AI Firmware (One-Time)

Requires [TuyaOpen SDK](https://github.com/tuya/TuyaOpen). On Windows PowerShell:

```powershell
cd firmware
$env:PYTHONUTF8 = "1"
$env:PYTHONIOENCODING = "utf-8"
$sdk = "$env:USERPROFILE\TuyaOpenIDE\TuyaOpenSDK"
$env:PATH = "$sdk\.venv\Scripts;$sdk\.tools\python\3.12.13\cpython-3.12.13-windows-x86_64-none;$sdk\.tools\make\4.4.1;$env:PATH"

python "$sdk\tos.py" build
& "$sdk\tools\tyutool\tyutool_cli.exe" --plain write -d t5 -p COM3 -f dist\tuya_os_t5_1.0.0\tuya_os_t5_QIO_1.0.0.bin
```

---

## 4. Connect T5 Board on the 3.5" Touchscreen

1. Power on the T5-AI Board — the native LVGL Setup Screen appears.
2. Tap **Scan Wi-Fi** → tap your **2.4 GHz** SSID → type password on the on-screen keyboard → tap **Join** (persisted in flash).
3. Tap the Bridge URL field, enter `ws://<SERVER_IP>:<PORT>/ws` (or `wss://<DOMAIN>/ws`), and tap **Set**.
4. `tuya_os.html` streams live onto the 3.5" LCD immediately.
