/**
 * @file app_squircle_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "app_squircle_gen.h"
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

static lv_style_t * app_squircle_style_subtle_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_squircle_style_txt_sub_dark_ref; /* set in create(), read by a binding callback */
static void app_squircle_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void app_squircle_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * app_squircle_create(lv_obj_t * parent, const void * icon, const char * label, const char * accent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "app_squircle_#");
        lv_obj_set_width(lv_button_0, 68);
        lv_obj_set_height(lv_button_0, 72);
        lv_obj_set_flex_flow(lv_button_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_button_0, 4, 0);
        lv_obj_set_style_bg_opa(lv_button_0, 0, 0);
        lv_obj_set_style_border_width(lv_button_0, 0, 0);
        lv_obj_set_style_pad_all(lv_button_0, 0, 0);

        lv_obj_add_style(lv_button_0, &style_press, LV_STATE_PRESSED);
        lv_obj_t * lv_obj_0 = lv_obj_create(lv_button_0);
        lv_obj_set_width(lv_obj_0, 52);
        lv_obj_set_height(lv_obj_0, 52);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_radius(lv_obj_0, 15, 0);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_subtle, 0);
        lv_obj_add_style(lv_obj_0, &style_subtle_dark, 0);
        app_squircle_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, app_squircle_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_add_style(lv_obj_0, &style_card_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_0, icon);
        lv_obj_set_style_image_recolor_opa(lv_image_0, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_0, lv_streq(accent, "coral") ? lv_color_hex(0xFF6B35) : lv_streq(accent, "emerald" ? 0x10B981 : (accent == "ochre" ? 0xB47B2B : (accent == "ink" ? 0x111113 : 0x294BFF))), 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, label);
        lv_obj_add_style(lv_label_0, &style_txt_sub, 0);
        lv_obj_add_style(lv_label_0, &style_txt_sub_dark, 0);
        app_squircle_style_txt_sub_dark_ref = &style_txt_sub_dark;
        lv_subject_add_observer_obj(subject_theme_dark, app_squircle_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        the_root = lv_button_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void app_squircle_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_squircle_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void app_squircle_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_squircle_style_txt_sub_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

