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
static void screen_home_2_screen_home_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_2_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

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
        lv_obj_set_style_flex_main_place(screen_home_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(screen_home_2, 10, 0);
        lv_obj_set_scrollable(screen_home_2, false);

        lv_obj_add_style(screen_home_2, &style_scr, 0);
        lv_obj_add_style(screen_home_2, &style_scr_dark, 0);
        screen_home_2_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_2_screen_home_2_style_enabled_cb, screen_home_2, NULL);
        lv_obj_add_screen_load_event(screen_home_2, LV_EVENT_GESTURE_RIGHT, screen_home, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 240, 0);
        lv_obj_add_screen_load_event(screen_home_2, LV_EVENT_GESTURE_LEFT, screen_home, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 240, 0);
        lv_obj_t * lv_obj_0 = lv_obj_create(screen_home_2);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "ALL APPS");
        lv_obj_add_style(lv_label_0, &style_txt_caption, 0);
        lv_obj_add_style(lv_label_0, &style_txt_caption_dark, 0);
        screen_home_2_style_txt_caption_dark_ref = &style_txt_caption_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_2_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "16 APPS");
        lv_obj_add_style(lv_label_1, &style_txt_muted, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(screen_home_2);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_track_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_EVENLY, 0);
        lv_obj_set_style_pad_row(lv_obj_1, 14, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * app_squircle_0 = app_squircle_create(lv_obj_1, icon_calendar, "Calendar", "coral");
        lv_obj_add_screen_load_event(app_squircle_0, LV_EVENT_CLICKED, screen_calendar, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_1 = app_squircle_create(lv_obj_1, icon_thermometer, "Climate", "coral");
        lv_obj_add_screen_load_event(app_squircle_1, LV_EVENT_CLICKED, screen_climate, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_2 = app_squircle_create(lv_obj_1, icon_calculator, "Calc", "ink");
        lv_obj_add_screen_load_event(app_squircle_2, LV_EVENT_CLICKED, screen_calc, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_3 = app_squircle_create(lv_obj_1, icon_settings, "Settings", "ink");
        lv_obj_add_screen_load_event(app_squircle_3, LV_EVENT_CLICKED, screen_settings, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_4 = app_squircle_create(lv_obj_1, icon_file_text, "Notes", "ochre");
        lv_obj_add_screen_load_event(app_squircle_4, LV_EVENT_CLICKED, screen_notes, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_5 = app_squircle_create(lv_obj_1, icon_mic, "AI", "cobalt");
        lv_obj_add_screen_load_event(app_squircle_5, LV_EVENT_CLICKED, screen_ai_rabbit, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_6 = app_squircle_create(lv_obj_1, icon_lamp, "Dimmer", "ochre");
        lv_obj_add_screen_load_event(app_squircle_6, LV_EVENT_CLICKED, screen_dimmer, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_7 = app_squircle_create(lv_obj_1, icon_lock, "Lock", "emerald");
        lv_obj_add_screen_load_event(app_squircle_7, LV_EVENT_CLICKED, screen_lock, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_8 = app_squircle_create(lv_obj_1, icon_timer, "Timer", "coral");
        lv_obj_add_screen_load_event(app_squircle_8, LV_EVENT_CLICKED, screen_timer, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_9 = app_squircle_create(lv_obj_1, icon_radar, "Radar", "emerald");
        lv_obj_add_screen_load_event(app_squircle_9, LV_EVENT_CLICKED, screen_radar, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_10 = app_squircle_create(lv_obj_1, icon_globe, "Browser", "cobalt");
        lv_obj_add_screen_load_event(app_squircle_10, LV_EVENT_CLICKED, screen_browser, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_11 = app_squircle_create(lv_obj_1, icon_cpu, "LED", "ochre");
        lv_obj_add_screen_load_event(app_squircle_11, LV_EVENT_CLICKED, screen_pcb_led, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_12 = app_squircle_create(lv_obj_1, icon_brush, "Wallpaper", "coral");
        lv_obj_add_screen_load_event(app_squircle_12, LV_EVENT_CLICKED, screen_paint, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_13 = app_squircle_create(lv_obj_1, icon_newspaper, "News", "ochre");
        lv_obj_add_screen_load_event(app_squircle_13, LV_EVENT_CLICKED, screen_news, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_14 = app_squircle_create(lv_obj_1, icon_zap, "Energy", "emerald");
        lv_obj_add_screen_load_event(app_squircle_14, LV_EVENT_CLICKED, screen_energy, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_15 = app_squircle_create(lv_obj_1, icon_sun, "Stand", "cobalt");
        lv_obj_add_screen_load_event(app_squircle_15, LV_EVENT_CLICKED, screen_stand, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(screen_home_2);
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

static void screen_home_2_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_2_style_txt_caption_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

