# Tuya OS v1.5.0 — LVGL 9.6 on the board

First release where the **LVGL Pro 9.6 UI runs on the T5-AI firmware**, built and
flashed, not just exported.

## Firmware

- SDK `liblvgl/v9` upgraded to **LVGL 9.6.0** (port + conf fixes documented in
  `firmware/LVGL_9.6_UPGRADE.md`).
- Generated Pro C wired into the firmware build (`tuya_home_os.c`, every
  `*_gen.c`, fonts, images) and started from `tuya_os_display_init()`.
- `LV_USE_OBJ_NAME` and `LV_USE_TRANSLATION` enabled (9.6 export needs them).
- `tos.py build` → **BUILD SUCCESS**, flashed over `COM3 @ 921600` (QIO image).

## UI (51 XML files → C)

- 20 screens: clock-first home ×4 pages with 64px icon rail, lock, Control Center,
  Smart Stand QR, browser, timer, calendar, radar sweep, single-LED studio,
  Rabbit AI, dimmer, climate chart, calculator, scratchpad + dictation, settings
  (Look / Sound / System / A11y), wallpaper studio, news, energy, confirm sheet.
- **14 lock faces**: editorial, mono, compact, stacked, rail, minimal, 60-tick dial,
  bauhaus, solar horizon arc, Braun metal disc (tap to spin), rabbit mascot,
  split-flap, OLED thermal pulse, lunar orrery.
- Honest states everywhere: empty/error cards, no invented devices or numbers.
- Design system: semantic tokens, 4-step type scale, press feedback, audit at 0 drift.

## Fixes in this cycle

- Exporter nested-ternary bug → conditional styles at instance level
  (`<style name="tint_coral" enabled="{accent == 'coral'}"/>`).
- `enabled` belongs on the style **reference**, never on a `<styles>` definition.
- `pill_button` duplicate `<variants>` removed; `tone`/`accent` are string props.
- status island rebuilt without ternaries.

## Assets

`tuya_os_t5_QIO_1.0.0.bin` — flash with:

```bash
tyutool_cli write -d t5 -f tuya_os_t5_QIO_1.0.0.bin -p COMx -b 921600
```

## Known

- `tuya_hw_bridge.c` (live time/quote/news/energy subjects) is the next firmware step;
  screens currently show their honest empty states.
- Serial log baud/port on this board was not verified (flash itself succeeded).
- Backdrop blur / arclabel / lottie / conical gradients stay adapted (not in this LVGL).
