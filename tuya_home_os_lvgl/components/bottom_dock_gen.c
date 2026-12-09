/**
 * @file bottom_dock_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "bottom_dock_gen.h"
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

static lv_style_t * bottom_dock_style_card_dark_ref; /* set in create(), read by a binding callback */
static void bottom_dock_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * bottom_dock_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "bottom_dock_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 44);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_0, 8, 0);
        lv_obj_set_style_pad_right(lv_obj_0, 8, 0);
        lv_obj_set_style_pad_top(lv_obj_0, 4, 0);
        lv_obj_set_style_pad_bottom(lv_obj_0, 4, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        bottom_dock_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, bottom_dock_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_0, "Rabbit AI", "jet");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_obj_add_screen_load_event(pill_button_0, LV_EVENT_CLICKED, screen_ai_rabbit, LV_SCREEN_LOAD_ANIM_OVER_TOP, 240, 0);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_0, "PCB", "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_obj_add_screen_load_event(pill_button_1, LV_EVENT_CLICKED, screen_pcb_led, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_0, "Radar", "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);
        lv_obj_add_screen_load_event(pill_button_2, LV_EVENT_CLICKED, screen_radar, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        lv_obj_t * pill_button_3 = pill_button_create(lv_obj_0, "Set", "ghost");
        pill_button_set_size(pill_button_3, PILL_BUTTON_SIZE_SM);
        lv_obj_add_screen_load_event(pill_button_3, LV_EVENT_CLICKED, screen_settings, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 220, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void bottom_dock_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, bottom_dock_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

