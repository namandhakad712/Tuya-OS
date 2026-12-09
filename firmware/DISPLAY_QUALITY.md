# Display & board — what the T5AI can actually do (verified)

Sources: `.tuyaopen/ide/board.json`, `firmware/app_default.config`,
`firmware/.build/cache/using.config`, `TuyaOpenSDK/src/liblvgl/v9/conf/lv_conf.h`,
`TuyaOpenSDK/src/liblvgl/v9/lvgl/src/core/lv_obj_style_gen.h`.

## Board truth

| Thing | Reality | Consequence for UI |
|---|---|---|
| Display | 3.5" 320×480, `CONFIG_TUYA_T5AI_BOARD_LCD_35565` | portrait 320×480 target, no second display |
| LED | **exactly one** onboard LED, `GPIO 9`, active-high, `pinLocked: true` | one LED screen, one `subject_led_on`, no D1/D2/D3/RGB rows |
| Board LED kconfig | `null` (always active) | firmware drives it directly with TAL GPIO |
| Touch | GT1151 (`CONFIG_ENABLE_LVGL_TP`) | gestures: swipe pages, pull-down shade |
| Memory | 8 MB flash, 16 MB PSRAM, 480 MHz M33 | PSRAM draw buffers, but keep per-frame work small |

The earlier "PCB LED" screen exposed IO4/IO7/IO12/RGB — those pins are not wired to
LEDs on this board. That screen is now a single indicator-LED control.

## Render settings (SDK, verified)

```c
CONFIG_LVGL_COLOR_DEPTH=16
CONFIG_ENABLE_LVGL_DUAL_DISP_BUFF=y     /* two buffers, no tearing */
CONFIG_ENABLE_LVGL_DRAW_BUF_PSRAM=y     /* buffers in PSRAM, not SRAM */

LV_DEF_REFR_PERIOD        10            /* 100 Hz tick, ~60 FPS target */
LV_DRAW_SW_COMPLEX        1             /* shadows, arcs, masks */
LV_DRAW_SW_DRAW_UNIT_CNT  1             /* single core; keep 1 unless idle */
LV_USE_DRAW_SW_ASM        LV_DRAW_SW_ASM_NONE   /* M33 has no Helium/NEON */
```

`firmware/src/tuya_os_display.c` already:
- initialises `tal_dma2d` and uses it for full-frame blits (`DMA2D fast-blit enabled`),
- uses `lv_snapshot_take(..., LV_COLOR_FORMAT_RGB565)` for the browser frame path.

## What "best quality" means here (and what not to do)

Do:
- keep **RGB565 + dual PSRAM buffers** (already set) — this is the quality/price sweet spot
- keep `LV_DEF_REFR_PERIOD 10`; raise to 16 only if a screen drops frames
- prefer **partial invalidation** (LVGL does it); avoid full-screen `lv_obj_invalidate`
- use `transform_scale` on press (already) — cheap, no re-layout
- keep ambient animations to opacity/transform (dither breath, LED pulse, radar sweep)

Don't:
- don't enable `LV_DRAW_SW_DRAW_UNIT_CNT 2` on a single-core M33 — it only adds sync cost
- don't use `lv_snapshot` per frame (it allocates a full RGB565 screen: ~300 KB)
- don't add backdrop blur — not in this LVGL, and a full-screen blur is the most
  expensive effect on a software renderer
- don't animate layout properties (width/height/pad) — animate transform/opa instead

## Repaint budget

320×480 RGB565 = 300 KB per full frame. At 60 FPS that is 18 MB/s of bus traffic;
the T5 handles it with DMA2D blits, but any effect that touches the whole screen
(blur, full-screen opacity animation, snapshot) must stay out of the frame loop.
Screen-level opacity animations are fine because LVGL still only redraws dirty areas.
