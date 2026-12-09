# AGENTS.md — Tuya-OS repository map

This repo ships three things that must stay in sync: the **LVGL Pro UI** (XML),
the **T5 firmware** that runs it, and the **Altare bridge** (Node + Chromium) that
streams the cloud browser and proxies AI/news.

## Layout

```
tuya-os/
├── bridge/                     Node bridge — the only server you deploy
│   ├── bridge.js               Express + ws + playwright-core; /ws, /browser, /dashboard,
│   │                           /api/*, screencast, Groq, HN news, paint + native snapshots
│   ├── package.json            node 22, express, ws, playwright-core, sharp (optional)
│   └── drawings/               generated PNGs (git-ignored in prod, Docker volume)
├── web/                        static UI served by the bridge
│   ├── browser_home.html       "Pinned" start page used inside the cloud browser
│   ├── dashboard.html          desktop control room (mirror, telemetry, native capture)
│   └── tuya_os.html            legacy web dashboard (kept for /tuya_os.html only)
├── firmware/                   TuyaOpen T5-AI firmware (C, LVGL 9.1 from the SDK)
│   ├── src/                    tuya_app_main.c, tuya_os_display.c, tuya_os_ws.c, …
│   ├── include/                public headers
│   ├── app_default.config      Kconfig for the board (fonts, LVGL, drivers)
│   └── dist/                   build output (tuya_os_t5_QIO_*.bin)
├── tuya_home_os_lvgl/          LVGL Pro v9.6 project — the real UI source
│   ├── project.xml             320×480 target, lvgl_version 9.6.0, theme=simple
│   ├── globals.xml             colors, spacing, fonts, 24+ subjects, shared styles, icons
│   ├── components/             reusable XML (top_bar, nav_strip, led_orb, app_squircle, …)
│   ├── screens/                permanent screens (home, browser, timer, settings, …)
│   ├── fonts/                  Instrument Serif + Montserrat TTF sources
│   ├── images/icons/svg/       Lucide SVG sources, converted by <convert> in globals.xml
│   ├── sim/                    desktop SDL simulator (editor tooling, not shipped)
│   └── AGENTS.md               LVGL Pro schema + one-file-at-a-time workflow
├── docs/                       GitHub Pages site + release notes + screenshots
├── Dockerfile                  production image (Node 22 + Chromium, healthcheck)
├── docker-compose.yml          one-command deploy, named volume for data
└── .env.example               optional GROQ_API_KEY / PUBLIC_URL
```

## Rules

1. **UI changes go in `tuya_home_os_lvgl/*.xml` first.** Never hand-write widgets in
   `firmware/src`. Export C with the editor (`Ctrl+E`) and keep generated
   `*_gen.c/h` beside the XML. The only handwritten C for the UI is the hardware
   bridge that writes `lv_subject_t`.
2. **Bridge is the product.** Docker is the supported deploy path:
   `docker compose up -d --build` then open `http://localhost:7860/dashboard`.
3. **Secrets never enter the repo.** `GROQ_API_KEY` comes from `.env` / env vars.
4. **Subject naming** is the contract between XML and C: `subject_*` in
   `globals.xml` is written by the firmware bridge.
5. **Docs** live in `docs/` (GitHub Pages) and must be updated with user-visible
   feature changes, not just release notes.

## Build / run

```bash
# UI: open tuya_home_os_lvgl/ in LVGL Pro, Ctrl+E to export
# Firmware
cd firmware && python "$OPEN_SDK/tos.py" build
# Bridge
cd bridge && npm ci && node bridge.js
# Production
docker compose up -d --build
```
