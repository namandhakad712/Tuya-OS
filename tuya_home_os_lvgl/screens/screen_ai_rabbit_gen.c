/**
 * @file screen_ai_rabbit_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_ai_rabbit_gen.h"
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

static lv_style_t * screen_ai_rabbit_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_ai_rabbit_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_ai_rabbit_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_ai_rabbit_screen_ai_rabbit_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_ai_rabbit_ai_orb_stage_0_skin_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_ai_rabbit_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_ai_rabbit_set_subject_cb(lv_event_t * e);
static void screen_ai_rabbit_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_ai_rabbit_set_subject_cb_2(lv_event_t * e);
static void screen_ai_rabbit_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_ai_rabbit_set_subject_cb_3(lv_event_t * e);
static void screen_ai_rabbit_pill_button_3_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_ai_rabbit_set_subject_cb_4(lv_event_t * e);
static void screen_ai_rabbit_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_ai_rabbit_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_ai_rabbit_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_ai_rabbit_set_subject_cb_5(lv_event_t * e);
static void screen_ai_rabbit_set_subject_cb_6(lv_event_t * e);
static void screen_ai_rabbit_set_subject_cb_7(lv_event_t * e);
static void screen_ai_rabbit_set_subject_cb_8(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_ai_rabbit_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_ai_rabbit` is already initialized as a permanent screen. Returning with no change.");
        return screen_ai_rabbit;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_ai_rabbit = screen_ai_rabbit;
        lv_obj_set_name_static(screen_ai_rabbit, "screen_ai_rabbit_#");
        lv_obj_set_name(screen_ai_rabbit, "screen_ai_rabbit");
        lv_obj_set_flex_flow(screen_ai_rabbit, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_ai_rabbit, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_ai_rabbit, false);

        lv_obj_add_style(screen_ai_rabbit, &style_scr, 0);
        lv_obj_add_style(screen_ai_rabbit, &style_scr_dark, 0);
        screen_ai_rabbit_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_ai_rabbit_screen_ai_rabbit_style_enabled_cb, screen_ai_rabbit, NULL);
        top_bar_create(screen_ai_rabbit, "Rabbit AI", "TCLAW");

        lv_obj_t * ai_orb_stage_0 = ai_orb_stage_create(screen_ai_rabbit);
        lv_subject_add_observer_obj(subject_ai_skin, screen_ai_rabbit_ai_orb_stage_0_skin_variant_binding_cb, ai_orb_stage_0, NULL);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_ai_rabbit);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_0, "Rabbit", lv_subject_get_int(subject_ai_skin) == 0 ? "jet" : "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_ai_skin, screen_ai_rabbit_pill_button_0_tone_binding_cb, pill_button_0, NULL);
        lv_obj_add_event_cb(pill_button_0, screen_ai_rabbit_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_0, "Therm", lv_subject_get_int(subject_ai_skin) == 1 ? "jet" : "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_ai_skin, screen_ai_rabbit_pill_button_1_tone_binding_cb, pill_button_1, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_ai_rabbit_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_0, "Globe", lv_subject_get_int(subject_ai_skin) == 2 ? "jet" : "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_ai_skin, screen_ai_rabbit_pill_button_2_tone_binding_cb, pill_button_2, NULL);
        lv_obj_add_event_cb(pill_button_2, screen_ai_rabbit_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_3 = pill_button_create(lv_obj_0, "Wave", lv_subject_get_int(subject_ai_skin) == 3 ? "jet" : "ghost");
        pill_button_set_size(pill_button_3, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_ai_skin, screen_ai_rabbit_pill_button_3_tone_binding_cb, pill_button_3, NULL);
        lv_obj_add_event_cb(pill_button_3, screen_ai_rabbit_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_1 = lv_obj_create(screen_ai_rabbit);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 114);
        lv_obj_set_scrollable(lv_obj_1, true);
        lv_obj_add_style(lv_obj_1, &style_card, 0);
        lv_obj_add_style(lv_obj_1, &style_card_dark, 0);
        screen_ai_rabbit_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_ai_rabbit_lv_obj_1_style_enabled_cb, lv_obj_1, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_ai_reply, screen_ai_rabbit_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_obj_add_style(lv_label_0, &style_txt_body, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        screen_ai_rabbit_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_ai_rabbit_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_obj_2 = lv_obj_create(screen_ai_rabbit);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * pill_button_4 = pill_button_create(lv_obj_2, "Toggle LEDs", "cobalt");
        pill_button_set_size(pill_button_4, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_4, screen_ai_rabbit_set_subject_cb_5, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_4, screen_ai_rabbit_set_subject_cb_6, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_5 = pill_button_create(lv_obj_2, "Start 25m", "ghost");
        pill_button_set_size(pill_button_5, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_5, screen_ai_rabbit_set_subject_cb_7, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_5, screen_ai_rabbit_set_subject_cb_8, LV_EVENT_CLICKED, NULL);

        nav_strip_create(screen_ai_rabbit);

        the_root = screen_ai_rabbit;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_ai_rabbit_screen_ai_rabbit_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_ai_rabbit_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_ai_rabbit_ai_orb_stage_0_skin_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    ai_orb_stage_set_skin(obj, lv_subject_get_int(subject_ai_skin) == 1 ? AI_ORB_STAGE_SKIN_THERMAL : lv_subject_get_int(subject_ai_skin) == 2 ? AI_ORB_STAGE_SKIN_GLOBE : (lv_subject_get_int(subject_ai_skin) == 3 ? AI_ORB_STAGE_SKIN_WAVE : AI_ORB_STAGE_SKIN_RABBIT));
}

static void screen_ai_rabbit_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_ai_skin) == 0 ? "jet" : "ghost");
}

static void screen_ai_rabbit_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_ai_skin, 0);
}

static void screen_ai_rabbit_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_ai_skin) == 1 ? "jet" : "ghost");
}

static void screen_ai_rabbit_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_ai_skin, 1);
}

static void screen_ai_rabbit_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_ai_skin) == 2 ? "jet" : "ghost");
}

static void screen_ai_rabbit_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_ai_skin, 2);
}

static void screen_ai_rabbit_pill_button_3_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_ai_skin) == 3 ? "jet" : "ghost");
}

static void screen_ai_rabbit_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_ai_skin, 3);
}

static void screen_ai_rabbit_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_ai_rabbit_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_ai_rabbit_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_ai_reply));
}

static void screen_ai_rabbit_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_ai_rabbit_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_ai_rabbit_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_io4, !lv_subject_get_int(subject_led_io4));
}

static void screen_ai_rabbit_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_string(subject_ai_reply, "Toggled GPIO_04 LED on your Tuya T5 PCB!");
}

static void screen_ai_rabbit_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_running, 1);
}

static void screen_ai_rabbit_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_string(subject_ai_reply, "25-minute Focus Pomodoro started!");
}

