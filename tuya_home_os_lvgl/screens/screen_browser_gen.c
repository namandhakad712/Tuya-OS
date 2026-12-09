/**
 * @file screen_browser_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_browser_gen.h"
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

static lv_style_t * screen_browser_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_browser_style_subtle_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_browser_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_browser_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_browser_screen_browser_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_browser_top_bar_0_right_tag_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_browser_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_browser_lv_obj_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_browser_lv_label_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_browser_lv_label_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_browser_lv_label_8_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_browser_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_browser` is already initialized as a permanent screen. Returning with no change.");
        return screen_browser;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];

        lv_obj_t * screen_browser = screen_browser;
        lv_obj_set_name_static(screen_browser, "screen_browser_#");
        lv_obj_set_name(screen_browser, "screen_browser");
        lv_obj_set_flex_flow(screen_browser, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_browser, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_browser, false);

        lv_obj_add_style(screen_browser, &style_scr, 0);
        lv_obj_add_style(screen_browser, &style_scr_dark, 0);
        screen_browser_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_browser_screen_browser_style_enabled_cb, screen_browser, NULL);
        lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s", (lv_subject_get_int(subject_browser_state) == 2 ? "OFFLINE" : "CONNECTING") ? "true" : "false");
        lv_obj_t * top_bar_0 = top_bar_create(screen_browser, "Browser", lv_subject_get_int(subject_browser_state) == 1 ? "LIVE" : eval_buf_1);
        lv_subject_add_observer_obj(subject_browser_state, screen_browser_top_bar_0_right_tag_binding_cb, top_bar_0, NULL);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_browser);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 44);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_0, 12, 0);
        lv_obj_set_style_pad_right(lv_obj_0, 6, 0);
        lv_obj_set_style_pad_column(lv_obj_0, 8, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_subtle, 0);
        lv_obj_add_style(lv_obj_0, &style_subtle_dark, 0);
        screen_browser_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_browser_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_0, icon_globe);
        lv_obj_set_width(lv_image_0, 18);
        lv_obj_set_height(lv_image_0, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_0, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_0, COL_COBALT, 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "Search Google or enter URL");
        lv_obj_set_style_text_color(lv_label_0, COL_MUTED_LIGHT, 0);
        lv_obj_set_style_text_font(lv_label_0, font_body_14, 0);
        lv_obj_set_flex_grow(lv_label_0, 1);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "GO");
        lv_obj_add_style(lv_label_1, &style_txt_cobalt, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(screen_browser);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 30);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_1, 6, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_1, "Google", "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_1, "Hacker News", "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_1, "Wikipedia", "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);

        lv_obj_t * pill_button_3 = pill_button_create(lv_obj_1, "GitHub", "ghost");
        pill_button_set_size(pill_button_3, PILL_BUTTON_SIZE_SM);

        lv_obj_t * lv_obj_2 = lv_obj_create(screen_browser);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_flex_grow(lv_obj_2, 1);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_2, 6, 0);
        lv_obj_set_style_pad_all(lv_obj_2, 10, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_card, 0);
        lv_obj_add_style(lv_obj_2, &style_card_dark, 0);
        screen_browser_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_browser_lv_obj_2_style_enabled_cb, lv_obj_2, NULL);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, lv_pct(100));
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_3, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &style_clean, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_2, "PINNED PAGES");
        lv_obj_add_style(lv_label_2, &style_txt_cobalt, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_3, "CLOUD");
        lv_obj_add_style(lv_label_3, &style_txt_muted, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_4, lv_pct(100));
        lv_obj_set_height(lv_obj_4, 46);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_4, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_4, 10, 0);
        lv_obj_set_style_pad_left(lv_obj_4, 8, 0);
        lv_obj_set_style_pad_right(lv_obj_4, 8, 0);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_add_style(lv_obj_4, &style_subtle, 0);
        lv_obj_t * lv_image_1 = lv_image_create(lv_obj_4);
        lv_image_set_src(lv_image_1, icon_globe);
        lv_obj_set_width(lv_image_1, 18);
        lv_obj_set_height(lv_image_1, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_1, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_1, COL_INK_LIGHT, 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_4);
        lv_obj_set_width(lv_obj_5, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_5, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_5, 2, 0);
        lv_obj_set_clickable(lv_obj_5, false);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_add_style(lv_obj_5, &style_clean, 0);
        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_4, "Tuya T5-AI Docs");
        lv_obj_add_style(lv_label_4, &style_txt_body, 0);
        lv_obj_add_style(lv_label_4, &style_txt_dark, 0);
        screen_browser_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_browser_lv_label_4_style_enabled_cb, lv_label_4, NULL);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_5, "developer.tuya.com");
        lv_obj_add_style(lv_label_5, &style_txt_muted, 0);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_6, lv_pct(100));
        lv_obj_set_height(lv_obj_6, 46);
        lv_obj_set_flex_flow(lv_obj_6, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_6, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_6, 10, 0);
        lv_obj_set_style_pad_left(lv_obj_6, 8, 0);
        lv_obj_set_style_pad_right(lv_obj_6, 8, 0);
        lv_obj_set_scrollable(lv_obj_6, false);
        lv_obj_add_style(lv_obj_6, &style_subtle, 0);
        lv_obj_t * lv_image_2 = lv_image_create(lv_obj_6);
        lv_image_set_src(lv_image_2, icon_newspaper);
        lv_obj_set_width(lv_image_2, 18);
        lv_obj_set_height(lv_image_2, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_2, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_2, COL_CORAL, 0);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_6);
        lv_obj_set_width(lv_obj_7, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_7, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_7, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_7, 2, 0);
        lv_obj_set_clickable(lv_obj_7, false);
        lv_obj_set_scrollable(lv_obj_7, false);
        lv_obj_add_style(lv_obj_7, &style_clean, 0);
        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_7);
        lv_label_set_text(lv_label_6, "Hacker News");
        lv_obj_add_style(lv_label_6, &style_txt_body, 0);
        lv_obj_add_style(lv_label_6, &style_txt_dark, 0);
        screen_browser_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_browser_lv_label_6_style_enabled_cb, lv_label_6, NULL);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_7);
        lv_label_set_text(lv_label_7, "news.ycombinator.com");
        lv_obj_add_style(lv_label_7, &style_txt_muted, 0);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_8, lv_pct(100));
        lv_obj_set_height(lv_obj_8, 46);
        lv_obj_set_flex_flow(lv_obj_8, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_8, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_8, 10, 0);
        lv_obj_set_style_pad_left(lv_obj_8, 8, 0);
        lv_obj_set_style_pad_right(lv_obj_8, 8, 0);
        lv_obj_set_scrollable(lv_obj_8, false);
        lv_obj_add_style(lv_obj_8, &style_subtle, 0);
        lv_obj_t * lv_image_3 = lv_image_create(lv_obj_8);
        lv_image_set_src(lv_image_3, icon_cpu);
        lv_obj_set_width(lv_image_3, 18);
        lv_obj_set_height(lv_image_3, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_3, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_3, COL_EMERALD, 0);

        lv_obj_t * lv_obj_9 = lv_obj_create(lv_obj_8);
        lv_obj_set_width(lv_obj_9, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_9, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_9, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_9, 2, 0);
        lv_obj_set_clickable(lv_obj_9, false);
        lv_obj_set_scrollable(lv_obj_9, false);
        lv_obj_add_style(lv_obj_9, &style_clean, 0);
        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_8, "LVGL Pro Docs");
        lv_obj_add_style(lv_label_8, &style_txt_body, 0);
        lv_obj_add_style(lv_label_8, &style_txt_dark, 0);
        screen_browser_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_browser_lv_label_8_style_enabled_cb, lv_label_8, NULL);

        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_9, "lvgl.io/docs/pro");
        lv_obj_add_style(lv_label_9, &style_txt_muted, 0);

        lv_obj_t * lv_label_10 = lv_label_create(screen_browser);
        lv_label_set_text(lv_label_10, "Full web pages render in the Altare Cloud Browser");
        lv_obj_add_style(lv_label_10, &style_txt_muted, 0);

        the_root = screen_browser;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_browser_screen_browser_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_browser_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_browser_top_bar_0_right_tag_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s", (lv_subject_get_int(subject_browser_state) == 2 ? "OFFLINE" : "CONNECTING") ? "true" : "false");
    top_bar_set_right_tag(obj, lv_subject_get_int(subject_browser_state) == 1 ? "LIVE" : eval_buf_1);
}

static void screen_browser_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_browser_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_browser_lv_obj_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_browser_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_browser_lv_label_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_browser_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_browser_lv_label_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_browser_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_browser_lv_label_8_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_browser_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

