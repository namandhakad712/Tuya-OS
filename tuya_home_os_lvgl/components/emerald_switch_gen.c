/**
 * @file emerald_switch_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "emerald_switch_gen.h"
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

static lv_style_t * emerald_switch_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * emerald_switch_style_txt_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * emerald_switch_style_txt_sub_dark_ref; /* set in create(), read by a binding callback */
static void emerald_switch_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void emerald_switch_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void emerald_switch_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * emerald_switch_create(lv_obj_t * parent, const char * title, const char * subtitle, lv_subject_t * target)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "emerald_switch_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        emerald_switch_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, emerald_switch_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_1, 2, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, title);
        lv_obj_add_style(lv_label_0, &style_txt_body, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        emerald_switch_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, emerald_switch_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, subtitle);
        lv_obj_set_hidden(lv_label_1, lv_streq(subtitle, ""));
        lv_obj_add_style(lv_label_1, &style_txt_sub, 0);
        lv_obj_add_style(lv_label_1, &style_txt_sub_dark, 0);
        emerald_switch_style_txt_sub_dark_ref = &style_txt_sub_dark;
        lv_subject_add_observer_obj(subject_theme_dark, emerald_switch_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        lv_obj_t * lv_switch_0 = lv_switch_create(lv_obj_0);
        lv_obj_set_width(lv_switch_0, 48);
        lv_obj_set_height(lv_switch_0, 26);
        lv_obj_bind_checked(lv_switch_0, target);
        lv_obj_add_style(lv_switch_0, &style_switch_track, 0);
        lv_obj_add_style(lv_switch_0, &style_switch_track_on, LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_0, &style_switch_track_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_0, &style_switch_knob, LV_PART_KNOB);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void emerald_switch_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, emerald_switch_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void emerald_switch_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, emerald_switch_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void emerald_switch_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, emerald_switch_style_txt_sub_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

