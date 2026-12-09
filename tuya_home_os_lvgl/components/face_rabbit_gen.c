/**
 * @file face_rabbit_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "face_rabbit_gen.h"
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

static void face_rabbit_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * face_rabbit_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "face_rabbit_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 216);
        lv_obj_set_style_radius(lv_obj_0, RADIUS_CARD, 0);
        lv_obj_set_style_clip_corner(lv_obj_0, true, 0);
        lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex(0x0A0B12), 0);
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
        lv_obj_set_style_pad_row(lv_obj_1, 8, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_2, 10, 0);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, 10);
        lv_obj_set_height(lv_obj_3, 24);
        lv_obj_set_style_radius(lv_obj_3, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_3, COL_WHITE, 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_4, 10);
        lv_obj_set_height(lv_obj_4, 24);
        lv_obj_set_style_radius(lv_obj_4, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_4, COL_WHITE, 0);
        lv_obj_set_style_bg_opa(lv_obj_4, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_5, 66);
        lv_obj_set_height(lv_obj_5, 42);
        lv_obj_set_style_radius(lv_obj_5, 20, 0);
        lv_obj_set_style_border_width(lv_obj_5, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_5, COL_WHITE, 0);
        lv_obj_set_style_bg_opa(lv_obj_5, (255 * 100 / 100), 0);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_5, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_5, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_5, 12, 0);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_6, 6);
        lv_obj_set_height(lv_obj_6, 10);
        lv_obj_set_style_radius(lv_obj_6, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_6, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_6, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_6, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_7, 6);
        lv_obj_set_height(lv_obj_7, 10);
        lv_obj_set_style_radius(lv_obj_7, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_7, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_7, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_7, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_8, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_8, 26);
        lv_obj_set_flex_flow(lv_obj_8, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_8, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(lv_obj_8, COL_WHITE, 0);
        lv_obj_set_style_bg_opa(lv_obj_8, (255 * 16 / 100), 0);
        lv_obj_set_style_radius(lv_obj_8, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_8, 0, 0);
        lv_obj_set_style_pad_left(lv_obj_8, 14, 0);
        lv_obj_set_style_pad_right(lv_obj_8, 14, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_8);
        lv_subject_add_observer_obj(subject_time_str, face_rabbit_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_set_style_text_color(lv_label_0, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_0, font_body_16, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "RABBIT • ONLINE");
        lv_obj_set_style_text_color(lv_label_1, COL_AURORA, 0);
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

static void face_rabbit_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

