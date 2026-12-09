/**
 * @file screen_quick_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_quick_gen.h"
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

static lv_style_t * screen_quick_style_glass_dark_ref; /* set in create(), read by a binding callback */
static void screen_quick_lv_obj_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_quick_lv_obj_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_quick_lv_obj_5_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_quick_lv_label_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_quick_lv_label_5_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_quick_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_quick` is already initialized as a permanent screen. Returning with no change.");
        return screen_quick;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_quick = screen_quick;
        lv_obj_set_name_static(screen_quick, "screen_quick_#");
        lv_obj_set_name(screen_quick, "screen_quick");
        lv_obj_set_style_bg_color(screen_quick, COL_BG_DARK, 0);
        lv_obj_set_style_bg_opa(screen_quick, (255 * 100 / 100), 0);
        lv_obj_set_style_pad_all(screen_quick, 14, 0);
        lv_obj_set_scrollable(screen_quick, false);

        lv_obj_add_screen_load_event(screen_quick, LV_EVENT_GESTURE_UP, screen_home, LV_SCREEN_LOAD_ANIM_OVER_BOTTOM, 260, 0);
        lv_obj_t * bayer_wallpaper_0 = bayer_wallpaper_create(screen_quick);
        bayer_wallpaper_set_pattern(bayer_wallpaper_0, BAYER_WALLPAPER_PATTERN_PERIWINKLE_WAVE);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_quick);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 14, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 34);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "CONTROL CENTER");
        lv_obj_set_style_text_color(lv_label_0, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_0, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_0, 2, 0);

        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_1, "Close", "jet");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_obj_add_screen_load_event(pill_button_0, LV_EVENT_CLICKED, screen_home, LV_SCREEN_LOAD_ANIM_OVER_BOTTOM, 220, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_2, 10, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, lv_pct(100));
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_3, 10, 0);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &style_glass, 0);
        lv_obj_add_style(lv_obj_3, &style_glass_dark, 0);
        screen_quick_style_glass_dark_ref = &style_glass_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_quick_lv_obj_3_style_enabled_cb, lv_obj_3, NULL);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_1, "DISPLAY");
        lv_obj_set_style_text_color(lv_label_1, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_1, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_1, 2, 0);

        setting_slider_row_create(lv_obj_3, "Brightness", subject_backlight, 10, 100);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_4, lv_pct(100));
        lv_obj_set_height(lv_obj_4, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_4, 10, 0);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_add_style(lv_obj_4, &style_glass, 0);
        lv_obj_add_style(lv_obj_4, &style_glass_dark, 0);
        screen_quick_style_glass_dark_ref = &style_glass_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_quick_lv_obj_4_style_enabled_cb, lv_obj_4, NULL);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_2, "AUDIO");
        lv_obj_set_style_text_color(lv_label_2, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_2, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_2, 2, 0);

        setting_slider_row_create(lv_obj_4, "Volume", subject_volume, 0, 100);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_5, lv_pct(100));
        lv_obj_set_height(lv_obj_5, 52);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_5, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_5, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_5, 12, 0);
        lv_obj_set_style_pad_right(lv_obj_5, 8, 0);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_add_style(lv_obj_5, &style_glass, 0);
        lv_obj_add_style(lv_obj_5, &style_glass_dark, 0);
        screen_quick_style_glass_dark_ref = &style_glass_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_quick_lv_obj_5_style_enabled_cb, lv_obj_5, NULL);
        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_3, "Obsidian Dark");
        lv_obj_add_style(lv_label_3, &style_txt_white, 0);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_6, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_6, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_6, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_6, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_6, 8, 0);
        lv_obj_set_clickable(lv_obj_6, false);
        lv_obj_set_scrollable(lv_obj_6, false);
        lv_obj_add_style(lv_obj_6, &style_clean, 0);
        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_6);
        lv_label_set_text(lv_label_4, "ON");
        lv_subject_add_observer_obj(subject_theme_dark, screen_quick_lv_label_4_hidden_binding_cb, lv_label_4, NULL);
        lv_obj_set_style_text_color(lv_label_4, lv_color_hex(0x34D399), 0);
        lv_obj_set_style_text_font(lv_label_4, font_micro, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_6);
        lv_label_set_text(lv_label_5, "OFF");
        lv_subject_add_observer_obj(subject_theme_dark, screen_quick_lv_label_5_hidden_binding_cb, lv_label_5, NULL);
        lv_obj_set_style_text_color(lv_label_5, lv_color_hex(0x9898A6), 0);
        lv_obj_set_style_text_font(lv_label_5, font_micro, 0);

        lv_obj_t * lv_switch_0 = lv_switch_create(lv_obj_6);
        lv_obj_set_width(lv_switch_0, 48);
        lv_obj_set_height(lv_switch_0, 26);
        lv_obj_bind_checked(lv_switch_0, subject_theme_dark);
        lv_obj_add_style(lv_switch_0, &style_switch_track, 0);
        lv_obj_add_style(lv_switch_0, &style_switch_track_on, LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_0, &style_switch_track_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_0, &style_switch_knob, LV_PART_KNOB);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_7, lv_pct(100));
        lv_obj_set_height(lv_obj_7, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_7, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_7, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_pad_column(lv_obj_7, 8, 0);
        lv_obj_set_scrollable(lv_obj_7, false);
        lv_obj_add_style(lv_obj_7, &style_clean, 0);
        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_7, "Smart Stand", "cobalt");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_MD);
        lv_obj_add_screen_load_event(pill_button_1, LV_EVENT_CLICKED, screen_stand, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 240, 0);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_7, "Lock", "jet");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_MD);
        lv_obj_add_screen_load_event(pill_button_2, LV_EVENT_CLICKED, screen_lock, LV_SCREEN_LOAD_ANIM_OVER_BOTTOM, 240, 0);

        the_root = screen_quick;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_quick_lv_obj_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_quick_style_glass_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_quick_lv_obj_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_quick_style_glass_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_quick_lv_obj_5_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_quick_style_glass_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_quick_lv_label_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_theme_dark) == 0);
}

static void screen_quick_lv_label_5_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_theme_dark) != 0);
}

