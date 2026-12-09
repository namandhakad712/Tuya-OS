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

static void screen_lock_bayer_wallpaper_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_bayer_wallpaper_0_pattern_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_lv_image_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_lv_image_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_lv_image_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_set_subject_cb(lv_event_t * e);
static void screen_lock_set_subject_cb_2(lv_event_t * e);
static void screen_lock_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_set_subject_cb_3(lv_event_t * e);
static void screen_lock_lock_clock_face_0_face_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_lv_label_3_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_lock_set_subject_cb_4(lv_event_t * e);
static void screen_lock_set_subject_cb_5(lv_event_t * e);
static void screen_lock_set_subject_cb_6(lv_event_t * e);
static void screen_lock_set_subject_cb_7(lv_event_t * e);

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
        lv_obj_set_style_bg_color(screen_lock, COL_BG_DARK, 0);
        lv_obj_set_style_bg_opa(screen_lock, (255 * 100 / 100), 0);
        lv_obj_set_style_pad_all(screen_lock, 0, 0);
        lv_obj_set_scrollable(screen_lock, false);

        lv_obj_t * bayer_wallpaper_0 = bayer_wallpaper_create(screen_lock);
        lv_subject_add_observer_obj(subject_lock_photo_idx, screen_lock_bayer_wallpaper_0_hidden_binding_cb, bayer_wallpaper_0, NULL);
        lv_subject_add_observer_obj(subject_lock_wp, screen_lock_bayer_wallpaper_0_pattern_variant_binding_cb, bayer_wallpaper_0, NULL);

        lv_obj_t * lv_image_0 = lv_image_create(screen_lock);
        lv_image_set_src(lv_image_0, photo_1);
        lv_obj_set_width(lv_image_0, lv_pct(100));
        lv_obj_set_height(lv_image_0, lv_pct(100));
        lv_image_set_inner_align(lv_image_0, LV_IMAGE_ALIGN_COVER);
        lv_subject_add_observer_obj(subject_lock_photo_idx, screen_lock_lv_image_0_hidden_binding_cb, lv_image_0, NULL);

        lv_obj_t * lv_image_1 = lv_image_create(screen_lock);
        lv_image_set_src(lv_image_1, photo_2);
        lv_obj_set_width(lv_image_1, lv_pct(100));
        lv_obj_set_height(lv_image_1, lv_pct(100));
        lv_image_set_inner_align(lv_image_1, LV_IMAGE_ALIGN_COVER);
        lv_subject_add_observer_obj(subject_lock_photo_idx, screen_lock_lv_image_1_hidden_binding_cb, lv_image_1, NULL);

        lv_obj_t * lv_image_2 = lv_image_create(screen_lock);
        lv_image_set_src(lv_image_2, photo_3);
        lv_obj_set_width(lv_image_2, lv_pct(100));
        lv_obj_set_height(lv_image_2, lv_pct(100));
        lv_image_set_inner_align(lv_image_2, LV_IMAGE_ALIGN_COVER);
        lv_subject_add_observer_obj(subject_lock_photo_idx, screen_lock_lv_image_2_hidden_binding_cb, lv_image_2, NULL);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_lock);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_style_bg_color(lv_obj_0, COL_BLACK, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_clickable(lv_obj_0, false);

        lv_obj_add_event_cb(screen_lock, screen_lock_set_subject_cb, LV_EVENT_GESTURE_LEFT, NULL);
        lv_obj_add_event_cb(screen_lock, screen_lock_set_subject_cb_2, LV_EVENT_GESTURE_RIGHT, NULL);
        lv_obj_t * lv_obj_1 = lv_obj_create(screen_lock);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 14, 0);
        lv_obj_set_style_bg_color(lv_obj_1, COL_BLACK, 0);
        lv_obj_set_style_bg_opa(lv_obj_1, (255 * 30 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_0, "IDLE STUDIO");
        lv_obj_set_style_text_color(lv_label_0, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_0, font_micro, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_2);
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_lock_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_add_style(lv_label_1, &style_txt_white, 0);

        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_2, "Clock Face", "cobalt");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_0, screen_lock_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lock_clock_face_0 = lock_clock_face_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_lock_lock_clock_face_0_face_variant_binding_cb, lock_clock_face_0, NULL);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_3, lv_pct(100));
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_3, 8, 0);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &style_clean, 0);
        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_3);
        lv_obj_set_width(lv_obj_4, lv_pct(100));
        lv_obj_set_height(lv_obj_4, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_4, 3, 0);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_add_style(lv_obj_4, &style_clean, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_4);
        lv_subject_add_observer_obj(subject_quote, screen_lock_lv_label_2_text_binding_cb, lv_label_2, NULL);
        lv_obj_set_width(lv_label_2, lv_pct(100));
        lv_label_set_long_mode(lv_label_2, LV_LABEL_LONG_MODE_WRAP);
        lv_obj_set_style_text_color(lv_label_2, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_2, font_body_16, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_4);
        lv_subject_add_observer_obj(subject_quote_author, screen_lock_lv_label_3_text_binding_cb, lv_label_3, NULL);
        lv_obj_set_style_text_color(lv_label_3, lv_color_hex(0xB9B9C6), 0);
        lv_obj_set_style_text_font(lv_label_3, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_3, 2, 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_3);
        lv_obj_set_width(lv_obj_5, lv_pct(100));
        lv_obj_set_height(lv_obj_5, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_5, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_add_style(lv_obj_5, &style_clean, 0);
        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_5, "Wave", "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_1, screen_lock_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_5, "Therm", "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_2, screen_lock_set_subject_cb_5, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_3 = pill_button_create(lv_obj_5, "Globe", "ghost");
        pill_button_set_size(pill_button_3, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_3, screen_lock_set_subject_cb_6, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_4 = pill_button_create(lv_obj_5, "Flora", "ghost");
        pill_button_set_size(pill_button_4, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_4, screen_lock_set_subject_cb_7, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_3);
        lv_obj_set_width(lv_button_0, lv_pct(100));
        lv_obj_set_height(lv_button_0, 38);
        lv_obj_set_style_bg_color(lv_button_0, COL_WHITE, 0);
        lv_obj_set_style_bg_opa(lv_button_0, (255 * 22 / 100), 0);
        lv_obj_set_style_border_width(lv_button_0, 1, 0);
        lv_obj_set_style_border_color(lv_button_0, COL_WHITE, 0);
        lv_obj_set_style_border_opa(lv_button_0, (255 * 35 / 100), 0);
        lv_obj_set_style_radius(lv_button_0, RADIUS_PILL, 0);
        lv_obj_set_flex_flow(lv_button_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_add_screen_load_event(lv_button_0, LV_EVENT_CLICKED, screen_home, LV_SCREEN_LOAD_ANIM_MOVE_TOP, 260, 0);
        lv_obj_t * lv_label_4 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_4, "TAP TO UNLOCK");
        lv_obj_add_style(lv_label_4, &style_txt_white, 0);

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

static void screen_lock_bayer_wallpaper_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_lock_photo_idx) != 3);
}

static void screen_lock_bayer_wallpaper_0_pattern_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    bayer_wallpaper_set_pattern(obj, lv_subject_get_int(subject_lock_wp) == 1 ? BAYER_WALLPAPER_PATTERN_THERMAL_OBSIDIAN : lv_subject_get_int(subject_lock_wp) == 2 ? BAYER_WALLPAPER_PATTERN_TILE_GLOBE : (lv_subject_get_int(subject_lock_wp) == 3 ? BAYER_WALLPAPER_PATTERN_BOTANICAL_STEM : (lv_subject_get_int(subject_lock_wp) == 4 ? BAYER_WALLPAPER_PATTERN_OCHRE_ARCH : (lv_subject_get_int(subject_lock_wp) == 5 ? BAYER_WALLPAPER_PATTERN_MONO_GRID : BAYER_WALLPAPER_PATTERN_PERIWINKLE_WAVE))));
}

static void screen_lock_lv_image_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_lock_photo_idx) != 0);
}

static void screen_lock_lv_image_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_lock_photo_idx) != 1);
}

static void screen_lock_lv_image_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_lock_photo_idx) != 2);
}

static void screen_lock_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_photo_idx, lv_subject_get_int(subject_lock_photo_idx) == 3 ? 0 : lv_subject_get_int(subject_lock_photo_idx) + 1);
}

static void screen_lock_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_photo_idx, lv_subject_get_int(subject_lock_photo_idx) == 0 ? 3 : lv_subject_get_int(subject_lock_photo_idx) - 1);
}

static void screen_lock_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%d%s", "FACE ", (int)((lv_subject_get_int(subject_lock_clock_style) + 1)), " / 14");
    lv_label_set_text(obj, eval_buf_1);
}

static void screen_lock_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, lv_subject_get_int(subject_lock_clock_style) == 13 ? 0 : lv_subject_get_int(subject_lock_clock_style) + 1);
}

static void screen_lock_lock_clock_face_0_face_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lock_clock_face_set_face(obj, lv_subject_get_int(subject_lock_clock_style) == 1 ? LOCK_CLOCK_FACE_FACE_MONO : (lv_subject_get_int(subject_lock_clock_style) == 2 ? LOCK_CLOCK_FACE_FACE_COMPACT : (lv_subject_get_int(subject_lock_clock_style) == 3 ? LOCK_CLOCK_FACE_FACE_STACKED : (lv_subject_get_int(subject_lock_clock_style) == 4 ? LOCK_CLOCK_FACE_FACE_RAIL : (lv_subject_get_int(subject_lock_clock_style) == 5 ? LOCK_CLOCK_FACE_FACE_MINIMAL : (lv_subject_get_int(subject_lock_clock_style) == 6 ? LOCK_CLOCK_FACE_FACE_DIAL : (lv_subject_get_int(subject_lock_clock_style) == 7 ? LOCK_CLOCK_FACE_FACE_BAUHAUS : (lv_subject_get_int(subject_lock_clock_style) == 8 ? LOCK_CLOCK_FACE_FACE_SOLAR : (lv_subject_get_int(subject_lock_clock_style) == 9 ? LOCK_CLOCK_FACE_FACE_METAL : (lv_subject_get_int(subject_lock_clock_style) == 10 ? LOCK_CLOCK_FACE_FACE_MASCOT : (lv_subject_get_int(subject_lock_clock_style) == 11 ? LOCK_CLOCK_FACE_FACE_FLIP : (lv_subject_get_int(subject_lock_clock_style) == 12 ? LOCK_CLOCK_FACE_FACE_PULSE : (lv_subject_get_int(subject_lock_clock_style) == 13 ? LOCK_CLOCK_FACE_FACE_ORRERY : LOCK_CLOCK_FACE_FACE_EDITORIAL)))))))))))));
}

static void screen_lock_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_quote));
}

static void screen_lock_lv_label_3_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_quote_author));
}

static void screen_lock_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_wp, 0);
}

static void screen_lock_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_wp, 1);
}

static void screen_lock_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_wp, 2);
}

static void screen_lock_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_wp, 3);
}

