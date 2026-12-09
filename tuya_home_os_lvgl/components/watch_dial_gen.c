/**
 * @file watch_dial_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "watch_dial_gen.h"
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

static void watch_dial_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void watch_dial_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * watch_dial_create(lv_obj_t * parent, lv_color_t accent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_dial;
    static lv_style_t style_dial_track;
    static lv_style_t style_dial_minor;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_dial);
        lv_style_init(&style_dial_track);
        lv_style_init(&style_dial_minor);

        lv_style_set_bg_color(&style_dial, lv_color_hex(0x0A0A0D));
        lv_style_set_bg_opa(&style_dial, (255 * 100 / 100));
        lv_style_set_radius(&style_dial, RADIUS_PILL);
        lv_style_set_border_width(&style_dial, 1);
        lv_style_set_border_color(&style_dial, lv_color_hex(0x2A2A32));
        lv_style_set_line_width(&style_dial_track, 1);
        lv_style_set_line_color(&style_dial_track, lv_color_hex(0x3A3A44));
        lv_style_set_line_opa(&style_dial_track, (255 * 100 / 100));
        lv_style_set_line_width(&style_dial_minor, 1);
        lv_style_set_line_color(&style_dial_minor, lv_color_hex(0x9898A6));
        lv_style_set_line_opa(&style_dial_minor, (255 * 70 / 100));
        lv_style_set_length(&style_dial_minor, 6);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "watch_dial_#");
        lv_obj_set_width(lv_obj_0, 200);
        lv_obj_set_height(lv_obj_0, 200);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_dial, 0);
        lv_obj_add_style(lv_obj_0, &style_card_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_scale_0 = lv_scale_create(lv_obj_0);
        lv_obj_set_width(lv_scale_0, 184);
        lv_obj_set_height(lv_scale_0, 184);
        lv_obj_set_align(lv_scale_0, LV_ALIGN_CENTER);
        lv_scale_set_mode(lv_scale_0, LV_SCALE_MODE_ROUND_INNER);
        lv_scale_set_total_tick_count(lv_scale_0, 60);
        lv_scale_set_major_tick_every(lv_scale_0, 5);
        lv_scale_set_label_show(lv_scale_0, false);
        lv_scale_set_angle_range(lv_scale_0, 270);
        lv_scale_set_rotation(lv_scale_0, 135);
        lv_scale_set_min_value(lv_scale_0, 0);
        lv_scale_set_max_value(lv_scale_0, 60);
        lv_obj_set_style_line_width(lv_scale_0, 2, LV_PART_INDICATOR);
        lv_obj_set_style_line_color(lv_scale_0, accent, LV_PART_INDICATOR);
        lv_obj_set_style_line_opa(lv_scale_0, (255 * 100 / 100), LV_PART_INDICATOR);
        lv_obj_set_style_length(lv_scale_0, 10, LV_PART_INDICATOR);
        lv_obj_add_style(lv_scale_0, &style_dial_track, 0);
        lv_obj_add_style(lv_scale_0, &style_dial_minor, LV_PART_ITEMS);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 6);
        lv_obj_set_height(lv_obj_1, 6);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_1, 14);
        lv_obj_set_style_radius(lv_obj_1, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_1, accent, 0);
        lv_obj_set_style_bg_opa(lv_obj_1, (255 * 100 / 100), 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_time_str, watch_dial_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_0, -10);
        lv_obj_set_style_text_color(lv_label_0, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_0, font_serif_64, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_date_str, watch_dial_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_1, 34);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0x9898A6), 0);
        lv_obj_set_style_text_font(lv_label_1, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_1, 2, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void watch_dial_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void watch_dial_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

