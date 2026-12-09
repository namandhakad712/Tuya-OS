# DESIGN.md — Tuya Home OS Visual & Interaction System

> **Target Hardware:** Tuya T5-AI (`320×480` 3.5" Portrait Capacitive LCD, `ILI9488` RGB565 + `GT1151QM` Touch, 480 MHz Cortex-M33, 16 MB PSRAM)  
> **UI Targets:** Web / Bridge HTML5 (`tuya_ha_design_system.html`) & Native **LVGL Pro v9.6.0 XML**

This document is the authoritative creative and engineering specification for AI agents and designers building new screens, widgets, and hardware apps for **Tuya Home OS**. Follow every token, motion rule, and anti-slop constraint strictly.

---

## 1. Aesthetic Manifesto: "Quantized Editorial Hardware"

Tuya Home OS merges three disciplines into one cohesive 3.5-inch object:
1. **Swiss Editorial Print:** Oversized classical serif numerals (`Instrument Serif`), crisp 1px architectural hairlines, generous whitespace, and zero muddy drop-shadows.
2. **Quantized Signal Art:** Instead of generic 24-bit CSS gradients (which cause ugly color banding on 16-bit RGB565 LCD panels), living surfaces use **4×4 Bayer ordered dithering**, **rotating micro-tile spheres**, **organic hex-packed clusters**, and **thermal pixel mosaics**.
3. **Tactile Physical Hardware:** Inspired by Braun / Teenage Engineering hardware and iOS spring physics—every button presses with physical detent (`scale(0.94)`), toggle switches snap with emerald confirmation, and direct manipulation (dragging a light curtain, tapping a PCB LED) replaces buried menus.

---

## 2. Color Token System (Light Gallery & Obsidian Thermal Dark)

> **LVGL Pro XML Rule:** Never use `#RRGGBB` in LVGL XML (it is parsed as a legacy constant and dropped). Always use **`0xRRGGBB`**.

| Semantic Role | CSS Token | Gallery Light (Hex / LVGL) | Obsidian Dark (Hex / LVGL) | Usage |
| :--- | :--- | :--- | :--- | :--- |
| **Page / Canvas** | `--bg-page` | `#F7F7F4` (`0xF7F7F4`) | `#050507` (`0x050507`) | Outer OS background |
| **Card Surface** | `--bg-surface` | `#FFFFFF` (`0xFFFFFF`) | `#0E0E12` (`0x0E0E12`) | Primary containers & app cards |
| **Subtle Well** | `--bg-subtle` | `#F1F1EC` (`0xF1F1EC`) | `#16161D` (`0x16161D`) | Nested pills, inputs, list rows |
| **Hairline Border** | `--border-hairline` | `#E5E5DF` (`0xE5E5DF`) | `#23232C` (`0x23232C`) | Mandatory `1px` card structure |
| **Primary Ink** | `--ink-primary` | `#111113` (`0x111113`) | `#F5F5F7` (`0xF5F5F7`) | Headlines, clocks, active icons |
| **Secondary Ink** | `--ink-secondary` | `#5C5C66` (`0x5C5C66`) | `#9898A6` (`0x9898A6`) | Captions, metadata, sub-labels |
| **Primary Accent** | `--cobalt` | `#294BFF` (`0x294BFF`) | `#6E82FF` (`0x6E82FF`) | Splines, active states, BLE blips |
| **Halftone Secondary**| `--periwinkle` | `#9EA4FF` (`0x9EA4FF`) | `#C084FC` (`0xC084FC`) | Breathing wave & globe highlights |
| **Energy / Heat** | `--coral` | `#FF6B35` (`0xFF6B35`) | `#FF7B47` (`0xFF7B47`) | Solar draw, Wi-Fi blips, alerts |
| **Surgical Active** | `--emerald` | `#10B981` (`0x10B981`) | `#22C55E` (`0x22C55E`) | Toggle switches, online status, PCB power |
| **Warm Classical** | `--ochre` | `#B47B2B` (`0xB47B2B`) | `#EAB308` (`0xEAB308`) | Notes, candle kelvin, classical dither |
| **Jet Action Pill** | `--pill-dark-bg` | `#111113` (`0x111113`) | `#F5F5F7` (`0xF5F5F7`) | Primary CTAs & active filter tabs |
| **PCB Solder Mask** | — | `#0C1A14` (`0x0C1A14`) | `#0C1A14` (`0x0C1A14`) | Hardware PCB circuit diagram backdrop |

---

## 3. Typography System

### Font Stack (Web / Bridge)
1. **Display / Editorial Numbers:** `Instrument Serif` (Regular `400`, letter-spacing `-0.025em`, tight line-height `0.86–1.05`). Used for hero clocks, climate degrees (`22.5°`), Pomodoro countdowns, calculator readout, and news headlines.
2. **UI & Body:** `Inter` (Regular `400`, Medium `500`, Semibold `600`). Used for app titles, device names, and readable copy.
3. **Telemetry & Hardware Labels:** `JetBrains Mono` (`font-variant-numeric: tabular-nums`). Used for RSSI (`-44 dBm`), `mA` draw, MAC addresses, bracket actions (`[ Scan ]`), and timestamps.

### LVGL Native Font Mapping (`globals.xml`)
- Hero Clock / Temperature → `lv_font_montserrat_48` (or `<tiny_ttf>` with `InstrumentSerif-Regular.ttf` at `size="54"`)
- Body / Card Titles → `lv_font_montserrat_14`
- Micro Telemetry / Badges → `lv_font_montserrat_12`

### Type Scale (`320×480` Portrait)
- **Lock / Timer Hero:** `68px – 84px` (`Instrument Serif`)
- **Card Display Stat:** `30px – 42px` (`Instrument Serif`)
- **Screen Header Title:** `12px` (`Inter 600`)
- **Primary Body / List:** `11px – 12px` (`Inter 400/500`)
- **Telemetry / Tags:** `9px – 10px` (`JetBrains Mono 500`, uppercase)

---

## 4. Layout Grid & `320×480` Touch Ergonomics

- **Viewport:** Exact `320px × 480px` portrait canvas.
- **Outer Padding:** `11px – 12px` horizontal, `6px – 8px` vertical.
- **Top Chrome (`30px`):** Left tabular clock (`20:22`), center obsidian **Dynamic Island pill** (`22px` height), right quick Lock/Menu trigger.
- **Bottom Chrome (`20px`):** Centered `96px × 4px` Home Gesture Indicator Bar (`30%` opacity).
- **Minimum Touch Target:** Interactive buttons, switches, and squircles (`54×54px`) maintain generous spacing (`6px – 8px` gap) so fingers never mis-tap on a 3.5" capacitive glass panel.
- **Card Radii:** Primary cards `16px`, nested wells `12px`, action pills `8px` (surgical jet) or `999px` (capsule), squircle icons `15px`.

---

## 5. Procedural Visual Engines (6 Signature Shaders)

AI agents creating new screens should compose backgrounds and data visualizations from these 6 deterministic algorithms (all portable to a 20-line C `lv_canvas` loop in PSRAM):

1. **4×4 Bayer Halftone Wave:** Evaluates a slow dual-sine luminance field against the 4×4 Bayer threshold matrix (`[0,8,2,10; 12,4,14,6; 3,11,1,9; 15,7,13,5] / 16`). Renders periwinkle tiles in Light mode and iridescent thermal hues in Dark mode.
2. **Split-Quantize Curtain:** Divides a control card at `splitX = (value / 100) * width`. Left side renders smooth analog glow; right side dissolves into floating quantized squares whose density decays with distance from the hairline.
3. **Cobalt Bezier Spline & Hex Cluster:** Draws quadratic Bezier paths from perimeter anchors into tight hexagonal dot clusters, with animated `4px` data packets traveling along each curve.
4. **Quantized Micro-Tile Sphere:** Projects a rotating 3D sphere onto a `6px` square grid, sizing each tile by Z-depth (`0.45 + 0.55 * z`) with coral (`#FF6B35`) highlights for active energy/load zones.
5. **Thermal Mosaic Presence:** Computes radial heat falloff from 1–2 moving focal centers and quantizes into `6px` tiles shifting from cobalt → magenta → coral → gold on true OLED black (`#050507`).
6. **Botanical Pixel Stem:** Plots a gentle swaying sine-curve stem with 2–3 radial bloom clusters thresholded through the Bayer matrix—ideal for air quality, weather, or plant sensors.

---

## 6. Motion & Spring Physics

| Interaction | Curve | Duration | Behavior |
| :--- | :--- | :--- | :--- |
| **App Open / Screen Push** | `cubic-bezier(0.32, 0.72, 0, 1)` | `280ms` | Fade + `translateY(14px) scale(0.96)` → `1.0` |
| **Lock Screen Slide** | `cubic-bezier(0.32, 0.72, 0, 1)` | `300ms` | Full-bleed vertical curtain `translateY(-100%)` → `0` |
| **Dynamic Island / Switch** | `cubic-bezier(0.22, 1.24, 0.36, 1)` | `240ms` | Subtle tactile overshoot bounce |
| **Button / Squircle Press** | `cubic-bezier(0.32, 0.72, 0, 1)` | `130ms` | Immediate detent `scale(0.94)` + soft `640Hz` sine tick |
| **PCB Copper Trace Flow** | `linear infinite` | `900ms` | Animated dashed current stroke (`stroke-dashoffset`) |

---

## 7. Core Component Patterns & Cross-App Continuity

- **Bracketed Actions (`[ ← Home ]`, `[ Scan ]`, `[ Style ]`):** Always monospace `10px`, zero background box, cobalt hover state. Used for navigation back links and secondary triggers.
- **Jet-Black Action Pills:** Sharp `8px` radius, high contrast (`#111113` in light, `#F5F5F7` in dark). Used for primary CTAs and active segmented tabs.
- **Emerald Hardware Switches:** `34×19px` pill that snaps to `#10B981` when active. Never replace with default browser checkboxes.
- **Cross-App Continuity (Connected OS Principle):**
  - **Paint → Lock Screen:** Canvas artwork can be promoted directly to the Lock Screen background (`Use as Lock BG`).
  - **Timer → Lock Screen & Dynamic Island:** Running a Pomodoro updates the Lock Screen widget pill and top Dynamic Island live.
  - **AI → Hardware & Apps:** Natural language commands in Rabbit AI directly control PCB LED patterns, start timers, or trigger RF radar scans.

---

## 8. Strict "Anti-Slop" Rules for AI Agents

1. **NO Exaggerated Sci-Fi Jargon:** Never write fake filler copy like *"Quantum Hyper-Mesh Neural Matrix Syncing..."*. Use crisp, real hardware language (`22.5° • 46%`, `42 mA`, `CH 37 • -44 dBm`, `25:00`).
2. **NO Generic Neon Slop:** Never use glowing purple-pink SaaS gradients, glassmorphism over noisy stock photos, or heavy `box-shadow` blobs. Rely on `1px` hairlines and tonal paper contrast.
3. **NO Dead Mockups:** Every switch, slider, keypad key, calendar cell, RF blip, and PCB LED must mutate real state and provide immediate visual/audio feedback.
4. **NO Browser `alert()` or `confirm()`:** Always use inline drawers, modal sheets, or the floating pill toast.
5. **Respect 320×480 Density:** Maximum 2 columns for cards, 4 columns for app icons/calculator keys, 7 columns for calendar grids. Never cause horizontal overflow.