# LVGL SDK flags — what the TuyaOpen `liblvgl/v9` build actually supports

The UI is authored in LVGL Pro 9.6 XML, but the firmware compiles against the
TuyaOpen SDK LVGL (`$HOME/TuyaOpenIDE/TuyaOpenSDK/src/liblvgl/v9`). Those two are
not the same feature set. This file records what was verified and what was changed.

## Verified in `src/liblvgl/v9/conf/lv_conf.h`

| Feature | Flag | State |
|---|---|---|
| Software complex draw (shadows, arcs, masks) | `LV_DRAW_SW_COMPLEX` | 1 |
| Arc / Canvas / Chart / Roller / Scale / Span | `LV_USE_*` | 1 |
| Tabview / Tileview | `LV_USE_TABVIEW`, `LV_USE_TILEVIEW` | 1 |
| GIF | `LV_USE_GIF` | 1 |
| Snapshot | `LV_USE_SNAPSHOT` | 1 |
| QR code | `LV_USE_QRCODE` | **changed 0 → 1** (sources already present in `src/libs/qrcode`) |
| TinyTTF | `LV_USE_TINY_TTF` | 0 — we ship pre-rendered `<bin>` fonts, so fine |
| Backdrop blur (`blur_backdrop`, `blur_radius`, `drop_shadow_*`) | — | **not in this LVGL (pre-9.2)** |
| `lv_arclabel`, `lv_lottie` | — | not in this LVGL / not in the Pro 9.6 XML schema |

## What this means for the XML

- `style_glass` uses translucency + `shadow_width` instead of `blur_backdrop`, so it
  compiles on 9.1 and still reads as a frosted card.
- `lv_qrcode` (Smart Stand) needs `LV_USE_QRCODE 1` — done in the SDK conf above.
  If the IDE regenerates `lv_conf.h`, re-apply that one line.
- Gradients are limited to `hor`/`ver`; conical/radial are not in the schema.
- Confirmed style APIs we rely on: `transform_scale_x/y`, `transform_pivot_x/y`,
  `shadow_width`, `shadow_opa`, `shadow_offset_y`, `bg_grad_dir` (hor/ver).

## Rebuild after changing SDK flags

```bash
cd firmware
tos.py clean && tos.py build
```

If `lv_qrcode` links fail, check that `LV_USE_CANVAS` is 1 (QRCode uses a draw buf)
and that `src/libs/qrcode/lv_qrcode.c` is in the component's source list.
