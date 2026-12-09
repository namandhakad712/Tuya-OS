/**
 * @file screen_paint_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_paint_gen.h"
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

static lv_style_t * screen_paint_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_paint_style_card_dark_ref; /* set in create(), read by a binding callback */
static void screen_paint_screen_paint_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_paint_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_paint_bayer_wallpaper_0_pattern_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_paint_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_paint_set_subject_cb(lv_event_t * e);
static void screen_paint_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_paint_set_subject_cb_2(lv_event_t * e);
static void screen_paint_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_paint_set_subject_cb_3(lv_event_t * e);
static void screen_paint_pill_button_3_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_paint_set_subject_cb_4(lv_event_t * e);
static void screen_paint_pill_button_4_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_paint_set_subject_cb_5(lv_event_t * e);
static void screen_paint_pill_button_5_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_paint_set_subject_cb_6(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_paint_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_paint` is already initialized as a permanent screen. Returning with no change.");
        return screen_paint;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_paint = screen_paint;
        lv_obj_set_name_static(screen_paint, "screen_paint_#");
        lv_obj_set_name(screen_paint, "screen_paint");
        lv_obj_set_flex_flow(screen_paint, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_paint, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_paint, false);

        lv_obj_add_style(screen_paint, &style_scr, 0);
        lv_obj_add_style(screen_paint, &style_scr_dark, 0);
        screen_paint_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_paint_screen_paint_style_enabled_cb, screen_paint, NULL);
        top_bar_create(screen_paint, "Wallpaper Studio", "BAYER");

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_paint);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 220);
        lv_obj_set_style_clip_corner(lv_obj_0, true, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        screen_paint_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_paint_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * bayer_wallpaper_0 = bayer_wallpaper_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_lock_wp, screen_paint_bayer_wallpaper_0_pattern_variant_binding_cb, bayer_wallpaper_0, NULL);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "9PX PITCH • ORDERED BAYER");
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_0, 12);
        lv_obj_set_y(lv_label_0, -10);
        lv_obj_add_style(lv_label_0, &style_txt_sub, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "APPLIED TO LOCK");
        lv_obj_set_align(lv_label_1, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_set_x(lv_label_1, -12);
        lv_obj_set_y(lv_label_1, -10);
        lv_obj_add_style(lv_label_1, &style_txt_cobalt, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(screen_paint);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_1, 8, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_2, "PATTERN");
        lv_obj_add_style(lv_label_2, &style_txt_muted, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_2, "Wave", lv_subject_get_int(subject_lock_wp) == 0 ? "jet" : "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_wp, screen_paint_pill_button_0_tone_binding_cb, pill_button_0, NULL);
        lv_obj_add_event_cb(pill_button_0, screen_paint_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_2, "Therm", lv_subject_get_int(subject_lock_wp) == 1 ? "jet" : "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_wp, screen_paint_pill_button_1_tone_binding_cb, pill_button_1, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_paint_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_2, "Globe", lv_subject_get_int(subject_lock_wp) == 2 ? "jet" : "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_wp, screen_paint_pill_button_2_tone_binding_cb, pill_button_2, NULL);
        lv_obj_add_event_cb(pill_button_2, screen_paint_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_3 = pill_button_create(lv_obj_2, "Flora", lv_subject_get_int(subject_lock_wp) == 3 ? "jet" : "ghost");
        pill_button_set_size(pill_button_3, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_wp, screen_paint_pill_button_3_tone_binding_cb, pill_button_3, NULL);
        lv_obj_add_event_cb(pill_button_3, screen_paint_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_3, lv_pct(100));
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_3, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &style_clean, 0);
        lv_obj_t * pill_button_4 = pill_button_create(lv_obj_3, "Ochre", lv_subject_get_int(subject_lock_wp) == 4 ? "jet" : "ghost");
        pill_button_set_size(pill_button_4, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_wp, screen_paint_pill_button_4_tone_binding_cb, pill_button_4, NULL);
        lv_obj_add_event_cb(pill_button_4, screen_paint_set_subject_cb_5, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_5 = pill_button_create(lv_obj_3, "Mono", lv_subject_get_int(subject_lock_wp) == 5 ? "jet" : "ghost");
        pill_button_set_size(pill_button_5, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_wp, screen_paint_pill_button_5_tone_binding_cb, pill_button_5, NULL);
        lv_obj_add_event_cb(pill_button_5, screen_paint_set_subject_cb_6, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_6 = pill_button_create(lv_obj_3, "Lock Screen", "cobalt");
        pill_button_set_size(pill_button_6, PILL_BUTTON_SIZE_SM);
        lv_obj_add_screen_load_event(pill_button_6, LV_EVENT_CLICKED, screen_lock, LV_SCREEN_LOAD_ANIM_OVER_BOTTOM, 240, 0);

        the_root = screen_paint;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_paint_screen_paint_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_paint_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_paint_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_paint_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_paint_bayer_wallpaper_0_pattern_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    bayer_wallpaper_set_pattern(obj, lv_subject_get_int(subject_lock_wp) == 1 ? BAYER_WALLPAPER_PATTERN_THERMAL_OBSIDIAN : lv_subject_get_int(subject_lock_wp) == 2 ? BAYER_WALLPAPER_PATTERN_TILE_GLOBE : (lv_subject_get_int(subject_lock_wp) == 3 ? BAYER_WALLPAPER_PATTERN_BOTANICAL_STEM : (lv_subject_get_int(subject_lock_wp) == 4 ? BAYER_WALLPAPER_PATTERN_OCHRE_ARCH : (lv_subject_get_int(subject_lock_wp) == 5 ? BAYER_WALLPAPER_PATTERN_MONO_GRID : BAYER_WALLPAPER_PATTERN_PERIWINKLE_WAVE))));
}

static void screen_paint_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_wp) == 0 ? "jet" : "ghost");
}

static void screen_paint_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_wp, 0);
}

static void screen_paint_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_wp) == 1 ? "jet" : "ghost");
}

static void screen_paint_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_wp, 1);
}

static void screen_paint_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_wp) == 2 ? "jet" : "ghost");
}

static void screen_paint_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_wp, 2);
}

static void screen_paint_pill_button_3_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_wp) == 3 ? "jet" : "ghost");
}

static void screen_paint_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_wp, 3);
}

static void screen_paint_pill_button_4_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_wp) == 4 ? "jet" : "ghost");
}

static void screen_paint_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_wp, 4);
}

static void screen_paint_pill_button_5_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_wp) == 5 ? "jet" : "ghost");
}

static void screen_paint_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_wp, 5);
}

