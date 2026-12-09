# PLAN — Tuya Home OS: from XML skeleton to a real device OS

Written after reading the LVGL open docs index and the Animation, Chart and SVG
modules (`lvgl.io/docs/open`). The point: LVGL already ships ~30 widgets, timelines,
observers, gradients, blur, vector/SVG, Lottie, charts, snapshot, scales and
translation. We were using maybe 15% of it.

## What we have today (honest)

- 13 screens, 22 components, 6 clock faces, animated dither wallpaper, LED orb.
- Only uses: `lv_obj`, `lv_label`, `lv_button`, `lv_image`, `lv_switch`, `lv_slider`,
  `lv_bar`, `lv_arc`, `lv_led`, `lv_tileview`-less swipe screens, timelines on 3 components.
- Not used at all: `lv_chart`, `lv_scale`, `lv_arclabel`, `lv_spangroup`, `lv_canvas`,
  `lv_gif`, `lv_animimg`, `lv_lottie`, `lv_tabview`, `lv_tileview`, `lv_calendar`,
  `lv_roller`, `lv_keyboard`, `lv_msgbox`, `lv_table`, `lv_buttonmatrix`, `lv_line`,
  gradients (`bg_grad_*`), `transform_*`, `blur_*`, layers, snapshot, translations,
  observers, gestures beyond screen load.

## Feature inventory → where it belongs in THIS OS

### A. Graphics / motion
| LVGL feature | Use in Tuya Home OS |
|---|---|
| `bg_grad_dir/color/stops` | Hero card + lock scrim + nav strip gradients (dither stays separate) |
| `shadow_*`, `drop_shadow_*` | Floating dock, clock pills, LED orb glow |
| `blur_backdrop` | Frosted quick-control sheet over wallpaper (Apple-style) |
| `transform_rotation/skew/scale` | Rail clock face, rotating radar sweep, cover-flow page transition |
| `lv_anim` timelines + `repeat_count="infinite"` | Dither breathing (done), LED modes (done), timer breathing ring, radar sweep, AI orb, equalizer |
| `lv_animimg` | Frame-animated glyphs (spinner, radar sweep, boot logo) without GIF |
| `lv_gif` / `lv_lottie` | Micro-illustrations on Lock/About; Lottie only if firmware lib available |
| `lv_snapshot` | "Use as Lock BG": snapshot any screen, not only Paint canvas |
| `lv_canvas` | Paint app, radar sweep drawing, sparkline buffer |

### B. Data & dashboards
| LVGL feature | Use |
|---|---|
| `lv_chart` (line/bar/scatter, cursor, update modes) | Climate 24h temperature, Energy draw, Timer focus history, Radar RSSI history |
| `lv_scale` (ticks + labels) | Clock face with hour ticks, PWM gauge, radar range ring labels |
| `lv_arclabel` | Curved "T U Y A   H O M E   O S" branding on lock/boot (verify availability in 9.1) |
| `lv_bar` range mode | Dual-value energy (solar vs grid) |
| `lv_span` / `spangroup` | Editorial copy with mixed fonts/colors (news reader, About) |
| `lv_table` / `lv_calendar` | Calendar screen (real month grid + agenda), settings matrix |

### C. Navigation & input (small screen)
| LVGL feature | Use |
|---|---|
| `lv_tileview` | Home 2-page swipe with tile snapping (replaces screen_load gesture hack) |
| `lv_tabview` | Settings categories (Appearance / Audio / Network / Hardware) |
| `lv_buttonmatrix` | Calculator keypad (real key matrix), PIN/lock pad |
| `lv_roller` / `lv_spinbox` | Timer minute wheel, PWM value |
| `lv_keyboard` | Notes/URL entry (with `lg` layout) |
| `lv_msgbox` | Confirm delete painting/note (replaces silent deletes) |
| `lv_menu` / `lv_list` | Settings drill-down, About/licenses |
| gestures (`lv_indev` gesture events) | Swipe pages, pull-down quick sheet, long-press shortcuts |

### D. System / polish
| LVGL feature | Use |
|---|---|
| `lv_translation` + `translations.xml` | EN/HI toggle for the whole UI (Hinglish product) |
| `lv_font` bin / `tiny_ttf` | Add a display face (Bebas/DM Serif) and a Devanagari face for Hindi |
| `fonts` with `symbols`/`range` | Trim flash: digits-only hero font, arrows for chips |
| `observers` (`bind_*`) | Already the contract; add `subject_*` for weather, battery, RAM |
| `lv_fs` + image decoders | Load user wallpapers/PNGs from flash instead of only procedural |
| `sysmon` / profiler (debug) | On-device FPS/RAM overlay behind a settings toggle |
| theme = simple | Keep; our tokens own the look |

## Phased roadmap

### P0 — visual jump, low risk (next 2 sessions)
1. **Home polish**: gradients on hero, shadow on nav strip, page transition via
   `transform_scale`/fade timeline; clock digits get a per-digit slide-up animation
   on minute change (C: update labels + play timeline).
2. **Lock**: frosted quick sheet (`blur_backdrop`), gradient scrim, `lv_scale` hour
   ticks behind the rail face, 6 faces already done.
3. **Settings**: `lv_tabview` categories + `lv_msgbox` confirmations; ON/OFF labels
   beside switches (C-free: two labels, one hidden by style? needs subject — add
   `subject_*_on` per toggle and show text).
4. **Nav**: real `lv_tileview` home pager, persistent tab bar; remove the gesture
   screen-load hack once tileview lands.

### P1 — signature features
5. **Climate**: `lv_chart` line chart (24h), gradient area under line (needs a small C
   draw hook), `lv_scale` axis. Values from `subject_climate_temp10`.
6. **Energy**: `lv_chart` stacked bars + `lv_bar` range + `lv_scale`; real watts only
   when a meter DP exists, otherwise system-load labelled.
7. **Radar**: `lv_anim` rotating sweep on a canvas + `lv_scale` range rings, RSSI
   history chart.
8. **Timer**: `lv_arc` with tick marks + `lv_scale`, breathing ring timeline,
   `lv_roller` minute picker.
9. **Paint**: `lv_canvas` with brush + `lv_snapshot` → lock background (C bridge).

### P2 — OS depth
10. **Quick Controls sheet**: pull-down over any screen, blur backdrop, brightness,
    volume, lock, theme switch (`subject_theme_dark`).
11. **Translation**: EN/HI with `translations.xml`; Hindi needs a Devanagari font bin.
12. **Notifications / toasts**: `lv_msgbox` + timed toast component with slide/fade.
13. **Boot/splash**: `lv_animimg` logo, `lv_arclabel` brand, snapshot transition.
14. **Wallpaper studio**: 6 procedural patterns + user PNG via `lv_fs`; snapshot any
    screen as wallpaper.

## Hard constraints / risks
- **Firmware is LVGL 9.1 (TuyaOpen SDK), editor is 9.6.** `lv_arclabel`, `lv_lottie`,
  SVG decoder, `blur_*`, `lv_chart` cursor/`LV_USE_VECTOR_GRAPHIC` may be missing in
  9.1. Every P1/P2 item must be checked against `firmware/app_default.config` and the
  SDK's LVGL Kconfig before promising it. If missing: either enable the module, or
  implement the effect with `lv_canvas` + `lv_anim` (portable).
- **Flash budget**: each bin font with a wide range costs ~20–80 KB. Add faces only
  with digits/latin subsets.
- **PSRAM**: canvas/snapshot buffers are large; allocate on demand, free on exit.
- **No dead mockups**: a chart must bind to a subject the bridge actually writes.

## Immediate next 3 files (after current validation is green)
1. `screens/screen_settings.xml` → tabview + explicit ON/OFF labels.
2. `screens/screen_climate.xml` → `lv_chart` + `lv_scale` (static demo data bound to
   `subject_climate_temp10` until the C bridge writes history).
3. `screens/screen_home.xml` → `lv_tileview` pager with tile snap animations.
