# LVGL 9.6 upgrade on the TuyaOpen SDK (T5AI) — what was done

Goal: the LVGL Pro 9.6 XML export calls 9.6 APIs; the SDK vendored 9.1.0.
Result: **firmware builds and packages against LVGL 9.6.0** on this machine.

Backup of the original library: `C:\Users\naman\TuyaOpenIDE\lvgl_v9.1.0_backup\lvgl`.

## Steps (reproducible)

1. Download `https://github.com/lvgl/lvgl/archive/refs/tags/v9.6.0.zip`.
2. Replace `TuyaOpenSDK/src/liblvgl/v9/lvgl/` with the extracted tree (keep `conf/` and `port/`).
3. Create `lvgl/lv_version.h` (9.6 ships only `lv_version.h.in`):

```c
#define LVGL_VERSION_MAJOR 9
#define LVGL_VERSION_MINOR 6
#define LVGL_VERSION_PATCH 0
#define LVGL_VERSION_INFO ""
```

4. `src/liblvgl/v9/conf/lv_conf.h`:
   - keep `LV_COLOR_DEPTH` (the SDK sets `LVGL_COLOR_DEPTH`);
   - add at file scope: `#define LV_COLOR_FORMAT_DEFAULT LV_COLOR_FORMAT_RGB565`
     (inside the `#ifdef LVGL_COLOR_DEPTH` branch it is skipped, which is why the
     9.6 `#warning` kept firing);
   - add `#define LV_DISABLE_ASSERT_HANDLER_INCLUDE_WARNING 1`.
5. `src/liblvgl/v9/port/lv_port_disp.c`: `lv_display_t` is private in 9.6.
   Replaced `disp->act_scr` access with `lv_display_get_screen_active(disp)` and a
   public `lv_obj_create(NULL)` fallback.
6. `platform/T5AI/toolchain_file.cmake`: dropped `-Werror` from `CMAKE_C_FLAGS`
   (old firmware C + 9.6 deprecations). Keep `-Wall`.
7. Build environment (this machine):
   - `make` via winget: `winget install ezwinports.make`
   - prepend its `bin`, the SDK venv `Scripts` (cmake/ninja) to `PATH`
   - `PYTHONIOENCODING=utf-8` + `PYTHONUTF8=1` (packaging script prints Chinese and
     crashes under the Windows charmap codec)
8. Build:

```powershell
$sdk = "C:\Users\naman\TuyaOpenIDE\TuyaOpenSDK"
$env:PATH = "<winget make bin>;$sdk\.venv\Scripts;$env:PATH"
$env:PYTHONIOENCODING = "utf-8"; $env:PYTHONUTF8 = "1"
& "$sdk\.venv\Scripts\python.exe" "$sdk\tos.py" build
```

## Result

```
====================[ BUILD SUCCESS ]===================
Target : tuya_os_t5_QIO_1.0.0.bin
Output : firmware/dist/tuya_os_t5_1.0.0
```

Artifacts: `tuya_os_t5_QIO_1.0.0.bin` (~4.0 MB), `UA` and `UG` variants.

## Not done yet

- The built firmware still runs the **old native C UI** in `firmware/src`.
  Wiring the generated LVGL Pro C (`tuya_home_os_lvgl/**/*_gen.c`) plus
  `tuya_hw_bridge.c` is the next step.
- `LV_USE_QRCODE` is 1 in the SDK conf; sources exist at
  `lvgl/src/libs/qrcode` in 9.6.
- Re-run `lvglpro`-exported symbol diff (`firmware/PORT_COMPAT.md`) after wiring.
