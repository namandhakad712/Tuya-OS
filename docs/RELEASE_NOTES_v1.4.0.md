# Tuya OS v1.4.0 — the XML UI release

This tag is the **LVGL Pro 9.6 UI project + bridge**, generated end-to-end. Firmware
binaries are not attached; the C export is in the repo and builds against the
TuyaOpen SDK (see `firmware/LVGL_SDK_FLAGS.md`).

## Highlights

- **51 XML files generate cleanly** (19 screens, 26 components, 14 lock faces).
- **Clock-first home**: 96px stacked ISO clock on ~75% of the screen, 64px icon rail
  with 4 apps, four swipe pages. No bottom tab bar — this is a 3.5" device.
- **14 lock faces**: editorial, mono, compact, stacked, rail, minimal, 60-tick dial,
  bauhaus, solar horizon arc, Braun metal disc (tap to spin), rabbit mascot,
  split-flap, OLED thermal pulse, lunar orrery. Swipe for bundled photo slides,
  live quote line, free-form clock face cycling.
- **Control Center**: pull-down shade with translucent glass cards, brightness,
  volume, dark toggle with ON/OFF text, Smart Stand and Lock shortcuts.
- **Smart Stand**: real `lv_qrcode` — Wi-Fi join, UPI, docs — 168px, three modes.
- **LED Studio**: the board has exactly one LED (GPIO 9, active high). Solid,
  Breathe, Blink, Heartbeat + brightness. No fake IO4/IO7/IO12 channels.
- **Honest states**: radar sweeps with an empty state (no invented devices), news and
  energy show what the bridge has not sent yet, calendar has no fake agenda.
- **Settings**: Look / Sound / System / A11y tabs, ON/OFF readouts on every toggle,
  destructive Reset behind a confirm sheet.
- **Notes**: scratchpad text area plus a dictation state (`subject_notes_dictating`)
  ready for the T5 mic + bridge STT.
- **Design system**: semantic colour tokens, 4-step type scale, press feedback on
  every button, `tools/audit_design.py` with 0 drift.

## Fixed in this cycle

- ambiguous variant options (`rabbit`/`thermal` owned by two components) → renamed
  lock faces to `mascot`/`pulse`, duplicate-option guard added to the audit.
- screen-level animation export bug (`easing` type) → sweep timeline moved into the
  `radar_sweep` component.
- editor exporter rejects `int|%` style props → press style uses integer transform.

## Verify

```bash
python tuya_home_os_lvgl/tools/audit_design.py     # flagged: 0
# LVGL Pro: open tuya_home_os_lvgl/, Ctrl+E (generate) → 51 files, all green
```

## Known gaps

- Firmware port of the exported C (SDK LVGL 9.1 vs editor 9.6) is the next milestone;
  `LV_USE_QRCODE 1` is already set in the local SDK conf.
- The editor's WASM preview needs `emsdk`, `ninja`, `cmake` on PATH; codegen does not.
- `blur_backdrop`, `lv_arclabel`, `lv_lottie`, conical gradients: not available in
  this SDK/editor combination, adapted rather than faked.
