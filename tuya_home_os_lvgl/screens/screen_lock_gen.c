/**
 * @file screen_lock_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_lock_gen.h"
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

static void screen_lock_set_subject_cb(lv_event_t * e);
static void screen_lock_set_subject_cb_2(lv_event_t * e);
static void screen_lock_bayer_wallpaper_0_pattern_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_lock_clock_face_0_face_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_set_subject_cb_3(lv_event_t * e);
static void screen_lock_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_lock_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_lock` is already initialized as a permanent screen. Returning with no change.");
        return screen_lock;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_lock = screen_lock;
        lv_obj_set_name_static(screen_lock, "screen_lock_#");
        lv_obj_set_name(screen_lock, "screen_lock");
        lv_obj_set_style_bg_color(screen_lock, lv_color_hex(0x050507), 0);
        lv_obj_set_style_bg_opa(screen_lock, (255 * 100 / 100), 0);
        lv_obj_set_style_pad_all(screen_lock, 0, 0);
        lv_obj_set_scrollable(screen_lock, false);

        lv_obj_add_screen_load_event(screen_lock, LV_EVENT_CLICKED, screen_home, LV_SCREEN_LOAD_ANIM_MOVE_TOP, 260, 0);
        lv_obj_add_event_cb(screen_lock, screen_lock_set_subject_cb, LV_EVENT_GESTURE_LEFT, NULL);
        lv_obj_add_event_cb(screen_lock, screen_lock_set_subject_cb_2, LV_EVENT_GESTURE_RIGHT, NULL);
        lv_obj_t * bayer_wallpaper_0 = bayer_wallpaper_create(screen_lock);
        lv_subject_add_observer_obj(subject_lock_wp, screen_lock_bayer_wallpaper_0_pattern_variant_binding_cb, bayer_wallpaper_0, NULL);

        lv_obj_t * lock_clock_face_0 = lock_clock_face_create(screen_lock);
        lv_obj_set_width(lock_clock_face_0, lv_pct(100));
        lv_obj_set_height(lock_clock_face_0, lv_pct(100));
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_lock_lock_clock_face_0_face_variant_binding_cb, lock_clock_face_0, NULL);

        lv_obj_t * pill_button_0 = pill_button_create(screen_lock, "Face", "ghost");
        lv_obj_set_align(pill_button_0, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_x(pill_button_0, -12);
        lv_obj_set_y(pill_button_0, 12);
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_0, screen_lock_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_label_0 = lv_label_create(screen_lock);
        lv_subject_add_observer_obj(subject_quote, screen_lock_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_set_width(lv_label_0, 240);
        lv_label_set_long_mode(lv_label_0, LV_LABEL_LONG_MODE_WRAP);
        lv_obj_set_style_text_align(lv_label_0, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_label_0, -58);
        lv_obj_set_style_text_color(lv_label_0, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_0, font_micro, 0);

        lv_obj_t * lv_label_1 = lv_label_create(screen_lock);
        lv_subject_add_observer_obj(subject_quote_author, screen_lock_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_set_align(lv_label_1, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_label_1, -34);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0x8A8A96), 0);
        lv_obj_set_style_text_font(lv_label_1, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_1, 2, 0);

        lv_obj_t * lv_label_2 = lv_label_create(screen_lock);
        lv_label_set_text(lv_label_2, "TAP TO UNLOCK");
        lv_obj_set_align(lv_label_2, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_label_2, -8);
        lv_obj_set_style_text_color(lv_label_2, lv_color_hex(0x8A8A96), 0);
        lv_obj_set_style_text_font(lv_label_2, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_2, 3, 0);

        the_root = screen_lock;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_lock_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, lv_subject_get_int(subject_lock_clock_style) == 13 ? 0 : lv_subject_get_int(subject_lock_clock_style) + 1);
}

static void screen_lock_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, lv_subject_get_int(subject_lock_clock_style) == 0 ? 13 : lv_subject_get_int(subject_lock_clock_style) - 1);
}

static void screen_lock_bayer_wallpaper_0_pattern_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    bayer_wallpaper_set_pattern(obj, lv_subject_get_int(subject_lock_wp) == 1 ? BAYER_WALLPAPER_PATTERN_THERMAL_OBSIDIAN : (lv_subject_get_int(subject_lock_wp) == 2 ? BAYER_WALLPAPER_PATTERN_TILE_GLOBE : (lv_subject_get_int(subject_lock_wp) == 3 ? BAYER_WALLPAPER_PATTERN_BOTANICAL_STEM : (lv_subject_get_int(subject_lock_wp) == 4 ? BAYER_WALLPAPER_PATTERN_OCHRE_ARCH : (lv_subject_get_int(subject_lock_wp) == 5 ? BAYER_WALLPAPER_PATTERN_MONO_GRID : BAYER_WALLPAPER_PATTERN_PERIWINKLE_WAVE)))));
}

static void screen_lock_lock_clock_face_0_face_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lock_clock_face_set_face(obj, lv_subject_get_int(subject_lock_clock_style) == 1 ? LOCK_CLOCK_FACE_FACE_MONO : (lv_subject_get_int(subject_lock_clock_style) == 2 ? LOCK_CLOCK_FACE_FACE_COMPACT : (lv_subject_get_int(subject_lock_clock_style) == 3 ? LOCK_CLOCK_FACE_FACE_STACKED : (lv_subject_get_int(subject_lock_clock_style) == 4 ? LOCK_CLOCK_FACE_FACE_RAIL : (lv_subject_get_int(subject_lock_clock_style) == 5 ? LOCK_CLOCK_FACE_FACE_MINIMAL : (lv_subject_get_int(subject_lock_clock_style) == 6 ? LOCK_CLOCK_FACE_FACE_DIAL : (lv_subject_get_int(subject_lock_clock_style) == 7 ? LOCK_CLOCK_FACE_FACE_BAUHAUS : (lv_subject_get_int(subject_lock_clock_style) == 8 ? LOCK_CLOCK_FACE_FACE_SOLAR : (lv_subject_get_int(subject_lock_clock_style) == 9 ? LOCK_CLOCK_FACE_FACE_METAL : (lv_subject_get_int(subject_lock_clock_style) == 10 ? LOCK_CLOCK_FACE_FACE_MASCOT : (lv_subject_get_int(subject_lock_clock_style) == 11 ? LOCK_CLOCK_FACE_FACE_FLIP : (lv_subject_get_int(subject_lock_clock_style) == 12 ? LOCK_CLOCK_FACE_FACE_PULSE : (lv_subject_get_int(subject_lock_clock_style) == 13 ? LOCK_CLOCK_FACE_FACE_ORRERY : LOCK_CLOCK_FACE_FACE_EDITORIAL)))))))))))));
}

static void screen_lock_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, lv_subject_get_int(subject_lock_clock_style) == 13 ? 0 : lv_subject_get_int(subject_lock_clock_style) + 1);
}

static void screen_lock_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_quote));
}

static void screen_lock_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_quote_author));
}

