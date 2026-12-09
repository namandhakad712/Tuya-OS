/**
 * @file nav_strip_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "nav_strip_gen.h"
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

static lv_style_t * nav_strip_style_card_dark_ref; /* set in create(), read by a binding callback */
static void nav_strip_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * nav_strip_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "nav_strip_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 42);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_0, 6, 0);
        lv_obj_set_style_pad_right(lv_obj_0, 6, 0);
        lv_obj_set_style_pad_top(lv_obj_0, 2, 0);
        lv_obj_set_style_pad_bottom(lv_obj_0, 2, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        nav_strip_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, nav_strip_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_0);
        lv_obj_set_width(lv_button_0, 52);
        lv_obj_set_height(lv_button_0, 34);
        lv_obj_set_style_bg_opa(lv_button_0, 0, 0);
        lv_obj_set_style_border_width(lv_button_0, 0, 0);
        lv_obj_set_style_pad_all(lv_button_0, 0, 0);
        lv_obj_add_screen_load_event(lv_button_0, LV_EVENT_CLICKED, screen_home, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 200, 0);
        lv_obj_t * lv_image_0 = lv_image_create(lv_button_0);
        lv_image_set_src(lv_image_0, icon_globe);
        lv_obj_set_width(lv_image_0, 18);
        lv_obj_set_height(lv_image_0, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_0, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_0, COL_COBALT, 0);

        lv_obj_t * lv_button_1 = lv_button_create(lv_obj_0);
        lv_obj_set_width(lv_button_1, 52);
        lv_obj_set_height(lv_button_1, 34);
        lv_obj_set_style_bg_opa(lv_button_1, 0, 0);
        lv_obj_set_style_border_width(lv_button_1, 0, 0);
        lv_obj_set_style_pad_all(lv_button_1, 0, 0);
        lv_obj_add_screen_load_event(lv_button_1, LV_EVENT_CLICKED, screen_timer, LV_SCREEN_LOAD_ANIM_FADE_IN, 200, 0);
        lv_obj_t * lv_image_1 = lv_image_create(lv_button_1);
        lv_image_set_src(lv_image_1, icon_timer);
        lv_obj_set_width(lv_image_1, 18);
        lv_obj_set_height(lv_image_1, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_1, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_1, COL_INK_LIGHT, 0);

        lv_obj_t * lv_button_2 = lv_button_create(lv_obj_0);
        lv_obj_set_width(lv_button_2, 52);
        lv_obj_set_height(lv_button_2, 34);
        lv_obj_set_style_bg_opa(lv_button_2, 0, 0);
        lv_obj_set_style_border_width(lv_button_2, 0, 0);
        lv_obj_set_style_pad_all(lv_button_2, 0, 0);
        lv_obj_add_screen_load_event(lv_button_2, LV_EVENT_CLICKED, screen_radar, LV_SCREEN_LOAD_ANIM_FADE_IN, 200, 0);
        lv_obj_t * lv_image_2 = lv_image_create(lv_button_2);
        lv_image_set_src(lv_image_2, icon_radar);
        lv_obj_set_width(lv_image_2, 18);
        lv_obj_set_height(lv_image_2, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_2, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_2, COL_INK_LIGHT, 0);

        lv_obj_t * lv_button_3 = lv_button_create(lv_obj_0);
        lv_obj_set_width(lv_button_3, 52);
        lv_obj_set_height(lv_button_3, 34);
        lv_obj_set_style_bg_opa(lv_button_3, 0, 0);
        lv_obj_set_style_border_width(lv_button_3, 0, 0);
        lv_obj_set_style_pad_all(lv_button_3, 0, 0);
        lv_obj_add_screen_load_event(lv_button_3, LV_EVENT_CLICKED, screen_ai_rabbit, LV_SCREEN_LOAD_ANIM_FADE_IN, 200, 0);
        lv_obj_t * lv_image_3 = lv_image_create(lv_button_3);
        lv_image_set_src(lv_image_3, icon_mic);
        lv_obj_set_width(lv_image_3, 18);
        lv_obj_set_height(lv_image_3, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_3, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_3, COL_INK_LIGHT, 0);

        lv_obj_t * lv_button_4 = lv_button_create(lv_obj_0);
        lv_obj_set_width(lv_button_4, 52);
        lv_obj_set_height(lv_button_4, 34);
        lv_obj_set_style_bg_opa(lv_button_4, 0, 0);
        lv_obj_set_style_border_width(lv_button_4, 0, 0);
        lv_obj_set_style_pad_all(lv_button_4, 0, 0);
        lv_obj_add_screen_load_event(lv_button_4, LV_EVENT_CLICKED, screen_settings, LV_SCREEN_LOAD_ANIM_FADE_IN, 200, 0);
        lv_obj_t * lv_image_4 = lv_image_create(lv_button_4);
        lv_image_set_src(lv_image_4, icon_settings);
        lv_obj_set_width(lv_image_4, 18);
        lv_obj_set_height(lv_image_4, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_4, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_4, COL_INK_LIGHT, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void nav_strip_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, nav_strip_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

