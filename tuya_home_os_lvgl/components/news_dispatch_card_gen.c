/**
 * @file news_dispatch_card_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "news_dispatch_card_gen.h"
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

static lv_style_t * news_dispatch_card_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * news_dispatch_card_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void news_dispatch_card_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void news_dispatch_card_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * news_dispatch_card_create(lv_obj_t * parent, const char * category, const char * headline)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "news_dispatch_card_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 6, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        news_dispatch_card_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, news_dispatch_card_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, category);
        lv_obj_add_style(lv_label_0, &style_txt_coral, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, headline);
        lv_obj_set_width(lv_label_1, lv_pct(100));
        lv_obj_add_style(lv_label_1, &style_txt_body, 0);
        lv_obj_add_style(lv_label_1, &style_txt_dark, 0);
        news_dispatch_card_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, news_dispatch_card_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void news_dispatch_card_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, news_dispatch_card_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void news_dispatch_card_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, news_dispatch_card_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

