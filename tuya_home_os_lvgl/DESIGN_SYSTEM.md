# Tuya Home OS — design system & E2E readiness

Status: **system is tokenised and audited** (`tools/audit_design.py` → `flagged: 0`).
Everything below is enforced by `globals.xml` + the audit script, not by convention alone.

## 1. Layers

### 1.1 Palette (raw tokens, never used directly in views)
`col_cobalt` `col_periwinkle` `col_aurora` `col_coral` `col_emerald` `col_ochre`
`col_amber` `col_violet` `col_sunset` `col_royal` `col_orbit`
`col_ink_light` `col_sub_light` `col_muted_light` `col_steel` `col_grey_300/400/500/600`
`col_surface_light` `col_subtle_light` `col_border_light` `col_bg_light`
`col_bg_dark` `col_surface_dark` `col_subtle_dark` `col_border_dark` `col_ink_dark`
`col_night` `col_midnight` `col_dial_bg` `col_paper` `col_white` `col_black`
`col_peach` `col_cream` `col_soft`

### 1.2 Type hierarchy (four steps only)
| Token | Font | Use |
|---|---|---|
| `style_txt_display` | Instrument Serif 96, tracking −6 | clock hero on home |
| `style_txt_h1` | Serif 64 | face time, big numbers |
| `style_txt_h2` | Serif 32 | section numbers, colon |
| `style_txt_body` / `_dark` | Montserrat 14/16 | titles, copy |
| `style_txt_caption` / `_dark` | Montserrat 12, tracking +3 | labels, meta |

Never introduce a fifth size; reuse the closest step.

### 1.3 Space / radius / hairline
`space_xs 4 · space_sm 8 · space_md 12 · space_lg 16`
`radius_sm 8 · radius_md 12 · radius_card 16 · radius_pill 999 · hairline 1`

### 1.4 Elevation & surfaces
`style_card` (+`_dark`) — 1px hairline, radius 16, transition on color
`style_subtle` (+`_dark`) — recessed rows
`style_float` — drop shadow for dock/floating controls
`style_glass` / `_dark` — translucent panel (9.1-safe: no backdrop blur)

### 1.5 Motion
- Press: `style_press` (scale 0.92, pivot 50%) on every `lv_button`
- Durations: 180–240ms state/transition, 320–480ms attention, 1800–3200ms ambient loops
- Ambient loops are `repeat_count="infinite"` timelines (dither, LED modes, thermal pulse)
- Screen changes: `move_left/right` for hierarchy, `over_top/bottom` for shades/lock

## 2. Component contract (Definition of Done)

A component is ready only when it has:
1. `<api>` props with `help` + `default`; `bindable="true"` for anything a subject feeds
2. light **and** dark styling (`subject_theme_dark`)
3. `style_press` if it extends `lv_button`
4. no raw hex outside the palette (audit enforces >8 per file; art files allowlisted)
5. no font outside `globals.xml`
6. a `<previews>` block at the size it is used
7. a real subject binding or a real in-XML action — no dead controls

Current inventory: **33 components**, **19 screens**, **14 lock clock faces**.

## 3. Screens & navigation (no mobile tab bar)

```
home (clock + 4-icon rail) ──swipe L/R── home_2 ── home_3 ── home_4
   │ swipe down
screen_quick (Control Center) ──> stand / lock
   │ tap clock
screen_lock (photos, quotes, 14 faces)
```

Every app screen owns a `top_bar` with a circular back button (home). Filters/pills
are the only horizontal chrome. No bottom nav by design — a 3.5" device, not a phone.

## 4. E2E pipeline

```bash
# 1. structure + token audit (this repo, no license needed)
python tuya_home_os_lvgl/tools/audit_design.py     # must print flagged: 0

# 2. LVGL Pro (needs your Pro license / editor)
#    Ctrl+E generate, Ctrl+B compile, screenshot each changed screen

# 3. firmware
cd firmware && tos.py build      # after lv_conf flags (see LVGL_SDK_FLAGS.md)
```

CI-worthy check: `audit_design.py` exits 1 on drift, 0 when clean.

## 5. Known platform limits (why some portal ideas are adapted)

| Portal asks | Reality | We ship |
|---|---|---|
| `LV_GRAD_DIR_CONICAL` / radial | schema + SDK expose hor/ver only | vertical gradient + tick ring + shadow (metal disc) |
| `blur_backdrop` | not in SDK LVGL (pre-9.2) | translucent + shadow glass |
| `lv_arclabel` | absent in SDK + Pro schema | cap-height serif rows |
| `lv_lottie` / `lv_svg` | absent in SDK build | native primitive mascots, procedural dither |
| `lv_qrcode` | flag was 0 | `LV_USE_QRCODE 1` set in SDK conf |
| online photos | no TLS image decoder in UI | bridge writes image to FS → `<file>` slot (next), bundled slides now |

## 6. Next engineering steps

1. Bridge → subjects writer (`tuya_hw_bridge.c` + WS messages): time, quote, news, energy, LED, photo slides
2. `<file>` image source + FS write path so online images replace bundled slides
3. Settings: per-toggle subjects for Wi-Fi/BLE already exist; add a `subject_accent_idx` that recalors `style_pill_cobalt`
4. Boot splash + app open/close shared-element transition

## Export gotcha: nested ternaries

The code exporter emits **invalid C** for nested ternaries inside colour/text
properties, e.g. `{a == 'x' ? 0xFF6B35 : (b == 'y' ? 0x10B981 : 0x294BFF)}` becomes
`lv_streq(a, "y" ? 0x10B981 : ...)`. Use **conditional styles** instead:

```xml
<style name="tint_coral" image_recolor="0xFF6B35" enabled="{accent == 'coral'}"/>
```

Applied in `app_rail`, `app_squircle`, `editorial_stat_card`, `pill_button`,
`calc_key`, `status_island`, `split_curtain_dimmer`. Keep expressions to two levels.
