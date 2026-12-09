/**
 * @file face_orrery_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "face_orrery_gen.h"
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

static void face_orrery_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void face_orrery_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * face_orrery_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "face_orrery_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 216);
        lv_obj_set_style_radius(lv_obj_0, RADIUS_CARD, 0);
        lv_obj_set_style_clip_corner(lv_obj_0, true, 0);
        lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex(0x070913), 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 100 / 100), 0);
        lv_obj_set_style_pad_all(lv_obj_0, 12, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_1, 10, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, 124);
        lv_obj_set_height(lv_obj_2, 124);
        lv_obj_set_style_radius(lv_obj_2, RADIUS_PILL, 0);
        lv_obj_set_style_bg_opa(lv_obj_2, 0, 0);
        lv_obj_set_style_border_width(lv_obj_2, 1, 0);
        lv_obj_set_style_border_color(lv_obj_2, COL_ORBIT, 0);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, 10);
        lv_obj_set_height(lv_obj_3, 10);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_3, -5);
        lv_obj_set_style_radius(lv_obj_3, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_3, COL_AMBER, 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_4, 26);
        lv_obj_set_height(lv_obj_4, 26);
        lv_obj_set_style_radius(lv_obj_4, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_4, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_4, (255 * 100 / 100), 0);
        lv_obj_set_style_shadow_width(lv_obj_4, 14, 0);
        lv_obj_set_style_shadow_color(lv_obj_4, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_shadow_opa(lv_obj_4, (255 * 60 / 100), 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_2);
        lv_subject_add_observer_obj(subject_time_str, face_orrery_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_label_0, -18);
        lv_obj_set_style_text_color(lv_label_0, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_0, font_micro, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "WAXING • 74%");
        lv_obj_set_style_text_color(lv_label_1, COL_AURORA, 0);
        lv_obj_set_style_text_font(lv_label_1, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_1, 2, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_date_str, face_orrery_lv_label_2_text_binding_cb, lv_label_2, NULL);
        lv_obj_set_style_text_color(lv_label_2, lv_color_hex(0x5C5C68), 0);
        lv_obj_set_style_text_font(lv_label_2, font_micro, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void face_orrery_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void face_orrery_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

