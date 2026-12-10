/**
 * @file empty_state_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "empty_state_gen.h"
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

static lv_style_t * empty_state_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * empty_state_style_subtle_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * empty_state_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void empty_state_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void empty_state_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void empty_state_lv_image_0_style_image_recolor_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void empty_state_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * empty_state_create(lv_obj_t * parent, const void * icon, const char * title, const char * hint)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "empty_state_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_0, 8, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 16, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        empty_state_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, empty_state_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 52);
        lv_obj_set_height(lv_obj_1, 52);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_radius(lv_obj_1, RADIUS_PILL, 0);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_subtle, 0);
        lv_obj_add_style(lv_obj_1, &style_subtle_dark, 0);
        empty_state_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, empty_state_lv_obj_1_style_enabled_cb, lv_obj_1, NULL);
        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_1);
        lv_image_set_src(lv_image_0, icon);
        lv_obj_set_width(lv_image_0, 22);
        lv_obj_set_height(lv_image_0, 22);
        lv_obj_set_style_image_recolor_opa(lv_image_0, (255 * 100 / 100), 0);
        lv_subject_add_observer_obj(subject_theme_dark, empty_state_lv_image_0_style_image_recolor_binding_cb, lv_image_0, NULL);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, title);
        lv_obj_add_style(lv_label_0, &style_txt_body, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        empty_state_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, empty_state_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, hint);
        lv_obj_set_width(lv_label_1, lv_pct(100));
        lv_label_set_long_mode(lv_label_1, LV_LABEL_LONG_MODE_WRAP);
        lv_obj_set_style_text_align(lv_label_1, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_1, &style_txt_muted, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void empty_state_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, empty_state_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void empty_state_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, empty_state_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void empty_state_lv_image_0_style_image_recolor_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_image_recolor(obj, lv_subject_get_int(subject_theme_dark) == 1 ? lv_color_hex(0x9898A6) : lv_color_hex(0x91919C), 0);
}

static void empty_state_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, empty_state_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

