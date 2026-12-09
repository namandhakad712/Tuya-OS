/**
 * @file screen_calendar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_calendar_gen.h"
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

static lv_style_t * screen_calendar_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_calendar_style_card_dark_ref; /* set in create(), read by a binding callback */
static void screen_calendar_screen_calendar_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_calendar_lv_calendar_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_calendar_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_calendar_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_calendar` is already initialized as a permanent screen. Returning with no change.");
        return screen_calendar;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_calendar = screen_calendar;
        lv_obj_set_name_static(screen_calendar, "screen_calendar_#");
        lv_obj_set_name(screen_calendar, "screen_calendar");
        lv_obj_set_flex_flow(screen_calendar, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_calendar, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_calendar, false);

        lv_obj_add_style(screen_calendar, &style_scr, 0);
        lv_obj_add_style(screen_calendar, &style_scr_dark, 0);
        screen_calendar_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_calendar_screen_calendar_style_enabled_cb, screen_calendar, NULL);
        top_bar_create(screen_calendar, "December 2026", "TODAY 09");

        lv_obj_t * lv_calendar_0 = lv_calendar_create(screen_calendar);
        lv_obj_set_width(lv_calendar_0, lv_pct(100));
        lv_obj_set_height(lv_calendar_0, 236);
        lv_calendar_set_today_year(lv_calendar_0, 2026);
        lv_calendar_set_today_month(lv_calendar_0, 12);
        lv_calendar_set_today_day(lv_calendar_0, 9);
        lv_calendar_set_shown_year(lv_calendar_0, 2026);
        lv_calendar_set_shown_month(lv_calendar_0, 12);
        lv_obj_set_style_radius(lv_calendar_0, RADIUS_CARD, 0);
        lv_obj_set_style_border_width(lv_calendar_0, 1, 0);
        lv_obj_set_style_border_color(lv_calendar_0, COL_BORDER_LIGHT, 0);
        lv_obj_add_style(lv_calendar_0, &style_card, 0);
        lv_obj_add_style(lv_calendar_0, &style_card_dark, 0);
        screen_calendar_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_calendar_lv_calendar_0_style_enabled_cb, lv_calendar_0, NULL);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_calendar);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 164);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 6, 0);
        lv_obj_set_scrollable(lv_obj_0, true);
        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        screen_calendar_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_calendar_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "UPCOMING AGENDA");
        lv_obj_add_style(lv_label_0, &style_txt_cobalt, 0);

        agenda_row_create(lv_obj_0, "19:00", "Tuya T5 LVGL Flash", lv_color_hex(0x294BFF));

        agenda_row_create(lv_obj_0, "21:15", "PCB GPIO Bench Test", lv_color_hex(0x10B981));

        nav_strip_create(screen_calendar);

        the_root = screen_calendar;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_calendar_screen_calendar_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_calendar_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_calendar_lv_calendar_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_calendar_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_calendar_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_calendar_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

