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
static lv_style_t * screen_home_2_style_txt_caption_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_home_2_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_home_2_screen_home_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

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
        lv_obj_set_flex_flow(screen_home_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(screen_home_2, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(screen_home_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(screen_home_2, false);

        lv_obj_add_style(screen_home_2, &style_scr, 0);
        lv_obj_add_style(screen_home_2, &style_scr_dark, 0);
        screen_home_2_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_2_screen_home_2_style_enabled_cb, screen_home_2, NULL);
        lv_obj_add_screen_load_event(screen_home_2, LV_EVENT_GESTURE_LEFT, screen_home_3, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 240, 0);
        lv_obj_add_screen_load_event(screen_home_2, LV_EVENT_GESTURE_RIGHT, screen_home, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 240, 0);
        lv_obj_t * lv_obj_0 = lv_obj_create(screen_home_2);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_flex_grow(lv_obj_0, 1);
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_date_str, screen_home_2_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_set_style_text_letter_space(lv_label_0, 3, 0);
        lv_obj_add_style(lv_label_0, &style_txt_caption, 0);
        lv_obj_add_style(lv_label_0, &style_txt_caption_dark, 0);
        screen_home_2_style_txt_caption_dark_ref = &style_txt_caption_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_2_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_1, subject_hh, NULL);
        lv_obj_add_style(lv_label_1, &style_txt_display, 0);
        lv_obj_add_style(lv_label_1, &style_txt_dark, 0);
        screen_home_2_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_2_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, ":");
        lv_obj_add_style(lv_label_2, &style_txt_h2, 0);
        lv_obj_add_style(lv_label_2, &style_txt_cobalt, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_3, subject_mm, NULL);
        lv_obj_add_style(lv_label_3, &style_txt_display, 0);
        lv_obj_add_style(lv_label_3, &style_txt_dark, 0);
        screen_home_2_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_2_lv_label_3_style_enabled_cb, lv_label_3, NULL);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_ampm, screen_home_2_lv_label_4_text_binding_cb, lv_label_4, NULL);
        lv_obj_set_style_text_letter_space(lv_label_4, 4, 0);
        lv_obj_add_style(lv_label_4, &style_txt_caption, 0);
        lv_obj_add_style(lv_label_4, &style_txt_caption_dark, 0);
        screen_home_2_style_txt_caption_dark_ref = &style_txt_caption_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_2_lv_label_4_style_enabled_cb, lv_label_4, NULL);

        lv_obj_t * lv_obj_1 = lv_obj_create(screen_home_2);
        lv_obj_set_width(lv_obj_1, 64);
        lv_obj_set_height(lv_obj_1, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_1, 8, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * app_rail_0 = app_rail_create(lv_obj_1, icon_calendar, "Calendar", "coral");
        lv_obj_add_screen_load_event(app_rail_0, LV_EVENT_CLICKED, screen_calendar, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_rail_1 = app_rail_create(lv_obj_1, icon_thermometer, "Climate", "coral");
        lv_obj_add_screen_load_event(app_rail_1, LV_EVENT_CLICKED, screen_climate, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_rail_2 = app_rail_create(lv_obj_1, icon_calculator, "Calc", "ink");
        lv_obj_add_screen_load_event(app_rail_2, LV_EVENT_CLICKED, screen_calc, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_rail_3 = app_rail_create(lv_obj_1, icon_settings, "Settings", "ink");
        lv_obj_add_screen_load_event(app_rail_3, LV_EVENT_CLICKED, screen_settings, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_2, 5, 0);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, 4);
        lv_obj_set_height(lv_obj_3, 4);
        lv_obj_set_style_radius(lv_obj_3, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_3, COL_BORDER_LIGHT, 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_4, 14);
        lv_obj_set_height(lv_obj_4, 4);
        lv_obj_set_style_radius(lv_obj_4, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_4, COL_COBALT, 0);
        lv_obj_set_style_bg_opa(lv_obj_4, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_5, 4);
        lv_obj_set_height(lv_obj_5, 4);
        lv_obj_set_style_radius(lv_obj_5, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_5, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_5, COL_BORDER_LIGHT, 0);
        lv_obj_set_style_bg_opa(lv_obj_5, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_6, 4);
        lv_obj_set_height(lv_obj_6, 4);
        lv_obj_set_style_radius(lv_obj_6, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_6, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_6, COL_BORDER_LIGHT, 0);
        lv_obj_set_style_bg_opa(lv_obj_6, (255 * 100 / 100), 0);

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
    lv_obj_set_style_enabled(obj, screen_home_2_style_txt_caption_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_home_2_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_2_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_home_2_lv_label_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_2_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_home_2_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_ampm));
}

static void screen_home_2_lv_label_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_2_style_txt_caption_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

