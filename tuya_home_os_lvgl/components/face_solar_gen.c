/**
 * @file face_solar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "face_solar_gen.h"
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

static void face_solar_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void face_solar_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void face_solar_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * face_solar_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "face_solar_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 216);
        lv_obj_set_style_radius(lv_obj_0, RADIUS_CARD, 0);
        lv_obj_set_style_clip_corner(lv_obj_0, true, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 12, 0);
        lv_obj_set_style_bg_grad_dir(lv_obj_0, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_color(lv_obj_0, COL_ROYAL, 0);
        lv_obj_set_style_bg_grad_color(lv_obj_0, COL_SUNSET, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "SOLAR ARC");
        lv_obj_set_style_text_color(lv_label_0, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_0, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_0, 2, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_time_str, face_solar_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_set_style_text_color(lv_label_1, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_1, font_micro, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_flex_grow(lv_obj_2, 1);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, lv_pct(100));
        lv_obj_set_height(lv_obj_3, 1);
        lv_obj_set_style_bg_color(lv_obj_3, COL_WHITE, 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 35 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_4, 18);
        lv_obj_set_height(lv_obj_4, 18);
        lv_obj_set_align(lv_obj_4, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_4, 42);
        lv_obj_set_style_radius(lv_obj_4, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_4, COL_AMBER, 0);
        lv_obj_set_style_bg_opa(lv_obj_4, (255 * 100 / 100), 0);
        lv_obj_set_style_shadow_width(lv_obj_4, 16, 0);
        lv_obj_set_style_shadow_color(lv_obj_4, COL_AMBER, 0);
        lv_obj_set_style_shadow_opa(lv_obj_4, (255 * 70 / 100), 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_2);
        lv_subject_add_observer_obj(subject_time_str, face_solar_lv_label_2_text_binding_cb, lv_label_2, NULL);
        lv_obj_set_style_text_color(lv_label_2, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_2, font_serif_64, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_3, "DAYLIGHT • 62%");
        lv_obj_set_style_text_color(lv_label_3, COL_CREAM, 0);
        lv_obj_set_style_text_font(lv_label_3, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_3, 2, 0);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_date_str, face_solar_lv_label_4_text_binding_cb, lv_label_4, NULL);
        lv_obj_set_style_text_color(lv_label_4, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_4, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_4, 2, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void face_solar_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void face_solar_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void face_solar_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

