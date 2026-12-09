/**
 * @file screen_home_2_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_home_2_gen.h"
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

static lv_style_t * screen_home_2_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_home_2_style_txt_sub_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_home_2_style_txt_hero_dark_ref; /* set in create(), read by a binding callback */
static void screen_home_2_screen_home_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_home_2_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_home_2` is already initialized as a permanent screen. Returning with no change.");
        return screen_home_2;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_home_2 = screen_home_2;
        lv_obj_set_name_static(screen_home_2, "screen_home_2_#");
        lv_obj_set_name(screen_home_2, "screen_home_2");
        lv_obj_set_flex_flow(screen_home_2, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_home_2, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_home_2, false);

        lv_obj_add_style(screen_home_2, &style_scr, 0);
        lv_obj_add_style(screen_home_2, &style_scr_dark, 0);
        screen_home_2_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_2_screen_home_2_style_enabled_cb, screen_home_2, NULL);
        lv_obj_add_screen_load_event(screen_home_2, LV_EVENT_GESTURE_RIGHT, screen_home, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 240, 0);
        lv_obj_t * lv_obj_0 = lv_obj_create(screen_home_2);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_flex_grow(lv_obj_0, 1);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 148);
        lv_obj_set_height(lv_obj_1, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 0, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_date_str, screen_home_2_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_set_style_text_letter_space(lv_label_0, 2, 0);
        lv_obj_add_style(lv_label_0, &style_txt_sub, 0);
        lv_obj_add_style(lv_label_0, &style_txt_sub_dark, 0);
        screen_home_2_style_txt_sub_dark_ref = &style_txt_sub_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_2_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_bind_text(lv_label_1, subject_hh, NULL);
        lv_obj_set_style_text_letter_space(lv_label_1, -4, 0);
        lv_obj_add_style(lv_label_1, &style_txt_hero, 0);
        lv_obj_add_style(lv_label_1, &style_txt_hero_dark, 0);
        screen_home_2_style_txt_hero_dark_ref = &style_txt_hero_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_2_lv_label_1_style_enabled_cb, lv_label_1, NULL);
        lv_obj_add_style(lv_label_1, &style_txt_clock_96, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_2, ":");
        lv_obj_add_style(lv_label_2, &style_txt_cobalt, 0);
        lv_obj_add_style(lv_label_2, &style_txt_clock_colon, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_1);
        lv_label_bind_text(lv_label_3, subject_mm, NULL);
        lv_obj_set_style_text_letter_space(lv_label_3, -4, 0);
        lv_obj_add_style(lv_label_3, &style_txt_hero, 0);
        lv_obj_add_style(lv_label_3, &style_txt_hero_dark, 0);
        screen_home_2_style_txt_hero_dark_ref = &style_txt_hero_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_2_lv_label_3_style_enabled_cb, lv_label_3, NULL);
        lv_obj_add_style(lv_label_3, &style_txt_clock_96, 0);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_ampm, screen_home_2_lv_label_4_text_binding_cb, lv_label_4, NULL);
        lv_obj_set_style_text_letter_space(lv_label_4, 3, 0);
        lv_obj_add_style(lv_label_4, &style_txt_muted, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, 1);
        lv_obj_set_height(lv_obj_2, lv_pct(72));
        lv_obj_set_style_bg_color(lv_obj_2, COL_HAIRLINE, 0);
        lv_obj_set_style_bg_opa(lv_obj_2, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_2, 0, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_3, 150);
        lv_obj_set_height(lv_obj_3, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_3, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_3, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_3, 8, 0);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &style_clean, 0);
        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_5, "ALL APPS");
        lv_obj_add_style(lv_label_5, &style_txt_muted, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_3);
        lv_obj_set_width(lv_obj_4, 150);
        lv_obj_set_height(lv_obj_4, 308);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_flex_main_place(lv_obj_4, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_track_place(lv_obj_4, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_add_style(lv_obj_4, &style_clean, 0);
        lv_obj_t * app_squircle_0 = app_squircle_create(lv_obj_4, icon_calendar, "Calendar", "coral");
        lv_obj_add_screen_load_event(app_squircle_0, LV_EVENT_CLICKED, screen_calendar, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_1 = app_squircle_create(lv_obj_4, icon_lamp, "Dimmer", "ochre");
        lv_obj_add_screen_load_event(app_squircle_1, LV_EVENT_CLICKED, screen_dimmer, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_2 = app_squircle_create(lv_obj_4, icon_thermometer, "Climate", "coral");
        lv_obj_add_screen_load_event(app_squircle_2, LV_EVENT_CLICKED, screen_climate, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_3 = app_squircle_create(lv_obj_4, icon_calculator, "Calc", "ink");
        lv_obj_add_screen_load_event(app_squircle_3, LV_EVENT_CLICKED, screen_calc, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_4 = app_squircle_create(lv_obj_4, icon_file_text, "Notes", "ochre");
        lv_obj_add_screen_load_event(app_squircle_4, LV_EVENT_CLICKED, screen_notes, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_5 = app_squircle_create(lv_obj_4, icon_mic, "AI", "cobalt");
        lv_obj_add_screen_load_event(app_squircle_5, LV_EVENT_CLICKED, screen_ai_rabbit, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_6 = app_squircle_create(lv_obj_4, icon_settings, "Settings", "ink");
        lv_obj_add_screen_load_event(app_squircle_6, LV_EVENT_CLICKED, screen_settings, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_7 = app_squircle_create(lv_obj_4, icon_lock, "Lock", "emerald");
        lv_obj_add_screen_load_event(app_squircle_7, LV_EVENT_CLICKED, screen_lock, LV_SCREEN_LOAD_ANIM_OVER_BOTTOM, 240, 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_3);
        lv_obj_set_width(lv_obj_5, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_5, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_5, 6, 0);
        lv_obj_set_clickable(lv_obj_5, false);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_add_style(lv_obj_5, &style_clean, 0);
        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_6, 4);
        lv_obj_set_height(lv_obj_6, 4);
        lv_obj_set_style_radius(lv_obj_6, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_6, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_6, COL_HAIRLINE, 0);
        lv_obj_set_style_bg_opa(lv_obj_6, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_7, 16);
        lv_obj_set_height(lv_obj_7, 4);
        lv_obj_set_style_radius(lv_obj_7, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_7, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_7, COL_COBALT, 0);
        lv_obj_set_style_bg_opa(lv_obj_7, (255 * 100 / 100), 0);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_6, "SWIPE BACK");
        lv_obj_add_style(lv_label_6, &style_txt_muted, 0);

        nav_strip_create(screen_home_2);

        the_root = screen_home_2;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_home_2_screen_home_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_2_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_home_2_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

static void screen_home_2_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_2_style_txt_sub_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_home_2_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_2_style_txt_hero_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_home_2_lv_label_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_2_style_txt_hero_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_home_2_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_ampm));
}

