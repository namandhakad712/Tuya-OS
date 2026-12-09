/**
 * @file pomo_dial_arc_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "pomo_dial_arc_gen.h"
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

static lv_style_t * pomo_dial_arc_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void pomo_dial_arc_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pomo_dial_arc_lv_label_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * pomo_dial_arc_create(lv_obj_t * parent, const char * caption, const char * unit_suffix, lv_subject_t * value_subj, int32_t min_val, int32_t max_val)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "pomo_dial_arc_#");
        lv_obj_set_width(lv_obj_0, 196);
        lv_obj_set_height(lv_obj_0, 196);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_arc_0 = lv_arc_create(lv_obj_0);
        lv_obj_set_width(lv_arc_0, 188);
        lv_obj_set_height(lv_arc_0, 188);
        lv_obj_set_align(lv_arc_0, LV_ALIGN_CENTER);
        lv_arc_set_min_value(lv_arc_0, min_val);
        lv_arc_set_max_value(lv_arc_0, max_val);
        lv_arc_set_bg_start_angle(lv_arc_0, 135);
        lv_arc_set_bg_end_angle(lv_arc_0, 45);
        lv_arc_bind_value(lv_arc_0, value_subj);
        lv_obj_set_style_arc_width(lv_arc_0, 10, 0);
        lv_obj_set_style_arc_color(lv_arc_0, lv_color_hex(0xE5E5DF), 0);
        lv_obj_set_style_arc_width(lv_arc_0, 10, LV_PART_INDICATOR);
        lv_obj_set_style_arc_color(lv_arc_0, COL_COBALT, LV_PART_INDICATOR);
        lv_obj_set_style_bg_color(lv_arc_0, COL_COBALT, LV_PART_KNOB);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_CENTER);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_1, 2, 0);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, caption);
        lv_obj_add_style(lv_label_0, &style_txt_cobalt, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_2);
        lv_label_bind_text(lv_label_1, value_subj, NULL);
        lv_obj_add_style(lv_label_1, &style_txt_hero, 0);
        lv_obj_add_style(lv_label_1, &style_txt_dark, 0);
        pomo_dial_arc_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, pomo_dial_arc_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_2, unit_suffix);
        lv_obj_add_style(lv_label_2, &style_txt_hero, 0);
        lv_obj_add_style(lv_label_2, &style_txt_dark, 0);
        pomo_dial_arc_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, pomo_dial_arc_lv_label_2_style_enabled_cb, lv_label_2, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void pomo_dial_arc_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pomo_dial_arc_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void pomo_dial_arc_lv_label_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pomo_dial_arc_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

