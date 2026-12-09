/**
 * @file screen_settings_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_settings_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_style_t * screen_settings_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_settings_style_card_dark_ref; /* set in create(), read by a binding callback */
static void screen_settings_screen_settings_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_settings_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_settings` is already initialized as a permanent screen. Returning with no change.");
        return screen_settings;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_settings = screen_settings;
        lv_obj_set_name_static(screen_settings, "screen_settings_#");
        lv_obj_set_name(screen_settings, "screen_settings");
        lv_obj_set_flex_flow(screen_settings, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_settings, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_settings, false);

        lv_obj_add_style(screen_settings, &style_scr, 0);
        lv_obj_add_style(screen_settings, &style_scr_dark, 0);
        screen_settings_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_screen_settings_style_enabled_cb, screen_settings, NULL);
        top_bar_create(screen_settings, "Settings", "OS v3.0");

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_settings);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 380);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 8, 0);
        lv_obj_set_scrollable(lv_obj_0, true);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        emerald_switch_create(lv_obj_0, "Obsidian Dark Mode", "OLED Thermal Theme", subject_theme_dark);

        setting_slider_row_create(lv_obj_0, "ILI9488 Backlight", subject_backlight, 20, 100);

        matrix_equalizer_create(lv_obj_0, "Speaker Gain", subject_volume);

        emerald_switch_create(lv_obj_0, "Wi-Fi 6 (2.4 GHz)", "Connected • 72 Mbps", subject_wifi_on);

        emerald_switch_create(lv_obj_0, "Bluetooth 5.4 LE", "Radar Scanner Ready", subject_ble_on);

        emerald_switch_create(lv_obj_0, "Touch Haptics", "640Hz Piezo Click", subject_haptics_on);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_1, 6, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_card, 0);
        lv_obj_add_style(lv_obj_1, &style_card_dark, 0);
        screen_settings_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_1_style_enabled_cb, lv_obj_1, NULL);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_0, "PSRAM USAGE");
        lv_obj_add_style(lv_label_0, &style_txt_sub, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_1, "2.1 / 16.0 MB");
        lv_obj_add_style(lv_label_1, &style_txt_cobalt, 0);

        lv_obj_t * lv_bar_0 = lv_bar_create(lv_obj_1);
        lv_obj_set_width(lv_bar_0, lv_pct(100));
        lv_obj_set_height(lv_bar_0, 8);
        lv_bar_set_min_value(lv_bar_0, 0);
        lv_bar_set_max_value(lv_bar_0, 100);
        lv_bar_set_value(lv_bar_0, 14, false);
        lv_obj_set_style_bg_color(lv_bar_0, lv_color_hex(0xE5E5DF), 0);
        lv_obj_set_style_bg_color(lv_bar_0, COL_COBALT, LV_PART_INDICATOR);

        nav_strip_create(screen_settings);

        the_root = screen_settings;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_settings_screen_settings_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

