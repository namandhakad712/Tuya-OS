/**
 * @file screen_timer_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_timer_gen.h"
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

static lv_style_t * screen_timer_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_timer_style_card_dark_ref; /* set in create(), read by a binding callback */
static void screen_timer_screen_timer_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_top_bar_0_right_tag_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_set_subject_cb(lv_event_t * e);
static void screen_timer_set_subject_cb_2(lv_event_t * e);
static void screen_timer_set_subject_cb_3(lv_event_t * e);
static void screen_timer_pill_button_3_label_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_set_subject_cb_4(lv_event_t * e);
static void screen_timer_set_subject_cb_5(lv_event_t * e);
static void screen_timer_set_subject_cb_6(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_timer_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_timer` is already initialized as a permanent screen. Returning with no change.");
        return screen_timer;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_timer = screen_timer;
        lv_obj_set_name_static(screen_timer, "screen_timer_#");
        lv_obj_set_name(screen_timer, "screen_timer");
        lv_obj_set_flex_flow(screen_timer, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_timer, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_timer, false);

        lv_obj_add_style(screen_timer, &style_scr, 0);
        lv_obj_add_style(screen_timer, &style_scr_dark, 0);
        screen_timer_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_timer_screen_timer_style_enabled_cb, screen_timer, NULL);
        lv_obj_t * top_bar_0 = top_bar_create(screen_timer, "Timer Suite", lv_subject_get_int(subject_pomo_running) == 1 ? "RUNNING" : "READY");
        lv_subject_add_observer_obj(subject_pomo_running, screen_timer_top_bar_0_right_tag_binding_cb, top_bar_0, NULL);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_timer);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 258);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        screen_timer_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_timer_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        pomo_dial_arc_create(lv_obj_0, "POMODORO FOCUS", ":00", subject_pomo_min, 5, 60);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_1, "25m Focus", "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_0, screen_timer_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_1, "5m Break", "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_1, screen_timer_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_1, "15m Rest", "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_2, screen_timer_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_2 = lv_obj_create(screen_timer);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_pad_column(lv_obj_2, 8, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * pill_button_3 = pill_button_create(lv_obj_2, lv_subject_get_int(subject_pomo_running) == 1 ? "Pause Focus" : "Start Focus", "jet");
        pill_button_set_size(pill_button_3, PILL_BUTTON_SIZE_MD);
        lv_subject_add_observer_obj(subject_pomo_running, screen_timer_pill_button_3_label_binding_cb, pill_button_3, NULL);
        lv_obj_add_event_cb(pill_button_3, screen_timer_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_4 = pill_button_create(lv_obj_2, "Reset 25m", "ghost");
        pill_button_set_size(pill_button_4, PILL_BUTTON_SIZE_MD);
        lv_obj_add_event_cb(pill_button_4, screen_timer_set_subject_cb_5, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_4, screen_timer_set_subject_cb_6, LV_EVENT_CLICKED, NULL);

        matrix_equalizer_create(screen_timer, "Focus Intensity", subject_pomo_min);

        nav_strip_create(screen_timer);

        the_root = screen_timer;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_timer_screen_timer_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_timer_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_timer_top_bar_0_right_tag_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    top_bar_set_right_tag(obj, lv_subject_get_int(subject_pomo_running) == 1 ? "RUNNING" : "READY");
}

static void screen_timer_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_timer_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_timer_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_min, 25);
}

static void screen_timer_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_min, 5);
}

static void screen_timer_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_min, 15);
}

static void screen_timer_pill_button_3_label_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_label(obj, lv_subject_get_int(subject_pomo_running) == 1 ? "Pause Focus" : "Start Focus");
}

static void screen_timer_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_running, !lv_subject_get_int(subject_pomo_running));
}

static void screen_timer_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_min, 25);
}

static void screen_timer_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_running, 0);
}

