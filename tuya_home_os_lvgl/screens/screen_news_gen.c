/**
 * @file screen_news_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_news_gen.h"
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

static lv_style_t * screen_news_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_news_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_news_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_news_screen_news_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_news_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_news_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_news_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_news_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_news` is already initialized as a permanent screen. Returning with no change.");
        return screen_news;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_news = screen_news;
        lv_obj_set_name_static(screen_news, "screen_news_#");
        lv_obj_set_name(screen_news, "screen_news");
        lv_obj_set_flex_flow(screen_news, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_news, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_news, false);

        lv_obj_add_style(screen_news, &style_scr, 0);
        lv_obj_add_style(screen_news, &style_scr_dark, 0);
        screen_news_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_news_screen_news_style_enabled_cb, screen_news, NULL);
        top_bar_create(screen_news, "News Dispatch", "CLOUD");

        empty_state_create(screen_news, icon_newspaper, "Waiting for a dispatch", "The bridge publishes three headlines and one reader body to subjects.");

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_news);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_flex_grow(lv_obj_0, 1);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 6, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 10, 0);
        lv_obj_set_scrollable(lv_obj_0, true);
        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        screen_news_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_news_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "READER");
        lv_obj_add_style(lv_label_0, &style_txt_cobalt, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_news_body, screen_news_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_set_width(lv_label_1, lv_pct(100));
        lv_label_set_long_mode(lv_label_1, LV_LABEL_LONG_MODE_WRAP);
        lv_obj_add_style(lv_label_1, &style_txt_body, 0);
        lv_obj_add_style(lv_label_1, &style_txt_dark, 0);
        screen_news_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_news_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(screen_news);
        lv_label_set_text(lv_label_2, "No demo headlines — this space stays quiet until real stories arrive.");
        lv_obj_add_style(lv_label_2, &style_txt_muted, 0);

        the_root = screen_news;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_news_screen_news_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_news_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_news_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_news_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_news_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_news_body));
}

static void screen_news_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_news_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

