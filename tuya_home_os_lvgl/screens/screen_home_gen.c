/**
 * @file screen_home_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_home_gen.h"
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

static lv_style_t * screen_home_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_home_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_home_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_home_screen_home_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_lv_button_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_bayer_wallpaper_0_pattern_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_home_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_home_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_home` is already initialized as a permanent screen. Returning with no change.");
        return screen_home;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_home = screen_home;
        lv_obj_set_name_static(screen_home, "screen_home_#");
        lv_obj_set_name(screen_home, "screen_home");
        lv_obj_set_flex_flow(screen_home, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_home, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_home, false);

        lv_obj_add_style(screen_home, &style_scr, 0);
        lv_obj_add_style(screen_home, &style_scr_dark, 0);
        screen_home_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_screen_home_style_enabled_cb, screen_home, NULL);
        lv_obj_t * status_island_0 = status_island_create(screen_home, "24C • T5 Ready");
        status_island_set_tone(status_island_0, STATUS_ISLAND_TONE_IDLE);

        lv_obj_t * lv_button_0 = lv_button_create(screen_home);
        lv_obj_set_width(lv_button_0, lv_pct(100));
        lv_obj_set_height(lv_button_0, 114);
        lv_obj_set_style_clip_corner(lv_button_0, true, 0);
        lv_obj_set_style_pad_all(lv_button_0, 0, 0);
        lv_obj_add_style(lv_button_0, &style_card, 0);
        lv_obj_add_style(lv_button_0, &style_card_dark, 0);
        screen_home_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_lv_button_0_style_enabled_cb, lv_button_0, NULL);
        lv_obj_add_screen_load_event(lv_button_0, LV_EVENT_CLICKED, screen_lock, LV_SCREEN_LOAD_ANIM_OVER_BOTTOM, 260, 0);
        lv_obj_t * bayer_wallpaper_0 = bayer_wallpaper_create(lv_button_0);
        lv_subject_add_observer_obj(subject_lock_wp, screen_home_bayer_wallpaper_0_pattern_variant_binding_cb, bayer_wallpaper_0, NULL);

        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_subject_add_observer_obj(subject_date_str, screen_home_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_0, 12);
        lv_obj_set_y(lv_label_0, 10);
        lv_obj_add_style(lv_label_0, &style_txt_cobalt, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_button_0);
        lv_subject_add_observer_obj(subject_time_str, screen_home_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_set_align(lv_label_1, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_1, 12);
        lv_obj_set_y(lv_label_1, -12);
        lv_obj_add_style(lv_label_1, &style_txt_hero, 0);
        lv_obj_add_style(lv_label_1, &style_txt_dark, 0);
        screen_home_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_home_lv_label_1_style_enabled_cb, lv_label_1, NULL);
        lv_subject_add_observer_obj(subject_lock_wp, screen_home_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_2, "480MHz • LVGL 9.6");
        lv_obj_set_align(lv_label_2, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_set_x(lv_label_2, -12);
        lv_obj_set_y(lv_label_2, -12);
        lv_obj_add_style(lv_label_2, &style_txt_sub, 0);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_home);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 156);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_track_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * app_squircle_0 = app_squircle_create(lv_obj_0, "TM", "Timer", "cobalt");
        lv_obj_add_screen_load_event(app_squircle_0, LV_EVENT_CLICKED, screen_timer, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_1 = app_squircle_create(lv_obj_0, "CL", "Calendar", "coral");
        lv_obj_add_screen_load_event(app_squircle_1, LV_EVENT_CLICKED, screen_calendar, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_2 = app_squircle_create(lv_obj_0, "RF", "Radar", "cobalt");
        lv_obj_add_screen_load_event(app_squircle_2, LV_EVENT_CLICKED, screen_radar, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_3 = app_squircle_create(lv_obj_0, "IO", "PCB LED", "emerald");
        lv_obj_add_screen_load_event(app_squircle_3, LV_EVENT_CLICKED, screen_pcb_led, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_4 = app_squircle_create(lv_obj_0, "LT", "Dimmer", "ochre");
        lv_obj_add_screen_load_event(app_squircle_4, LV_EVENT_CLICKED, screen_dimmer, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_5 = app_squircle_create(lv_obj_0, "22", "Climate", "coral");
        lv_obj_add_screen_load_event(app_squircle_5, LV_EVENT_CLICKED, screen_climate, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_6 = app_squircle_create(lv_obj_0, "=", "Calc", "ink");
        lv_obj_add_screen_load_event(app_squircle_6, LV_EVENT_CLICKED, screen_calc, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * app_squircle_7 = app_squircle_create(lv_obj_0, "NT", "Notes", "ochre");
        lv_obj_add_screen_load_event(app_squircle_7, LV_EVENT_CLICKED, screen_notes, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        bottom_dock_create(screen_home);

        the_root = screen_home;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_home_screen_home_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_home_lv_button_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_home_bayer_wallpaper_0_pattern_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    bayer_wallpaper_set_pattern(obj, lv_subject_get_int(subject_lock_wp) == 1 ? BAYER_WALLPAPER_PATTERN_THERMAL_OBSIDIAN : lv_subject_get_int(subject_lock_wp) == 2 ? BAYER_WALLPAPER_PATTERN_TILE_GLOBE : (lv_subject_get_int(subject_lock_wp) == 3 ? BAYER_WALLPAPER_PATTERN_BOTANICAL_STEM : (lv_subject_get_int(subject_lock_wp) == 4 ? BAYER_WALLPAPER_PATTERN_OCHRE_ARCH : (lv_subject_get_int(subject_lock_wp) == 5 ? BAYER_WALLPAPER_PATTERN_MONO_GRID : BAYER_WALLPAPER_PATTERN_PERIWINKLE_WAVE))));
}

static void screen_home_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

static void screen_home_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void screen_home_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_home_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1 || lv_subject_get_int(subject_lock_wp) == 1 || lv_subject_get_int(subject_lock_wp) == 2);
}

