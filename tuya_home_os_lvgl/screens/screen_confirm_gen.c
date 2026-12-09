/**
 * @file screen_confirm_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_confirm_gen.h"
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

static lv_style_t * screen_confirm_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_confirm_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_confirm_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_confirm_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_confirm_set_subject_cb(lv_event_t * e);
static void screen_confirm_set_subject_cb_2(lv_event_t * e);
static void screen_confirm_set_subject_cb_3(lv_event_t * e);
static void screen_confirm_set_subject_cb_4(lv_event_t * e);
static void screen_confirm_set_subject_cb_5(lv_event_t * e);
static void screen_confirm_set_subject_cb_6(lv_event_t * e);
static void screen_confirm_set_subject_cb_7(lv_event_t * e);
static void screen_confirm_set_subject_cb_8(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_confirm_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_confirm` is already initialized as a permanent screen. Returning with no change.");
        return screen_confirm;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_confirm = screen_confirm;
        lv_obj_set_name_static(screen_confirm, "screen_confirm_#");
        lv_obj_set_name(screen_confirm, "screen_confirm");
        lv_obj_set_flex_flow(screen_confirm, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_confirm, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(screen_confirm, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(screen_confirm, COL_BLACK, 0);
        lv_obj_set_style_bg_opa(screen_confirm, (255 * 60 / 100), 0);
        lv_obj_set_style_pad_all(screen_confirm, 18, 0);
        lv_obj_set_scrollable(screen_confirm, false);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_confirm);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 10, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 16, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        screen_confirm_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_confirm_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "DESTRUCTIVE");
        lv_obj_add_style(lv_label_0, &style_txt_coral, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "Clear this session?");
        lv_obj_set_width(lv_label_1, lv_pct(100));
        lv_label_set_long_mode(lv_label_1, LV_LABEL_LONG_MODE_WRAP);
        lv_obj_add_style(lv_label_1, &style_txt_h2, 0);
        lv_obj_add_style(lv_label_1, &style_txt_dark, 0);
        screen_confirm_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_confirm_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, "Timer, LED, theme and clock face go back to their defaults. Nothing on the board is erased.");
        lv_obj_set_width(lv_label_2, lv_pct(100));
        lv_label_set_long_mode(lv_label_2, LV_LABEL_LONG_MODE_WRAP);
        lv_obj_add_style(lv_label_2, &style_txt_muted, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_1, 8, 0);
        lv_obj_set_style_pad_top(lv_obj_1, 6, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_1, "Cancel", "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_MD);
        lv_obj_add_screen_load_event(pill_button_0, LV_EVENT_CLICKED, screen_settings, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 200, 0);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_1, "Reset session", "coral");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_MD);
        lv_obj_add_event_cb(pill_button_1, screen_confirm_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_confirm_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_confirm_set_subject_cb_3, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_confirm_set_subject_cb_4, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_confirm_set_subject_cb_5, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_confirm_set_subject_cb_6, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_confirm_set_subject_cb_7, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_confirm_set_subject_cb_8, LV_EVENT_CLICKED, NULL);
        lv_obj_add_screen_load_event(pill_button_1, LV_EVENT_CLICKED, screen_settings, LV_SCREEN_LOAD_ANIM_FADE_IN, 220, 0);

        the_root = screen_confirm;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_confirm_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_confirm_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_confirm_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_confirm_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_confirm_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_theme_dark, 0);
}

static void screen_confirm_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_on, 1);
}

static void screen_confirm_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_mode, 0);
}

static void screen_confirm_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_level, 70);
}

static void screen_confirm_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_running, 0);
}

static void screen_confirm_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_min, 25);
}

static void screen_confirm_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, 0);
}

static void screen_confirm_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_photo_idx, 0);
}

