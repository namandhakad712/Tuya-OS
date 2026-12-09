/**
 * @file screen_dimmer_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_dimmer_gen.h"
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

static lv_style_t * screen_dimmer_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_dimmer_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_dimmer_screen_dimmer_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_dimmer_top_bar_0_right_tag_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_dimmer_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_dimmer_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_dimmer_split_curtain_dimmer_0_kelvin_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_dimmer_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_dimmer_set_subject_cb(lv_event_t * e);
static void screen_dimmer_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_dimmer_set_subject_cb_2(lv_event_t * e);
static void screen_dimmer_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_dimmer_set_subject_cb_3(lv_event_t * e);
static void screen_dimmer_pill_button_3_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_dimmer_set_subject_cb_4(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_dimmer_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_dimmer` is already initialized as a permanent screen. Returning with no change.");
        return screen_dimmer;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];

        lv_obj_t * screen_dimmer = screen_dimmer;
        lv_obj_set_name_static(screen_dimmer, "screen_dimmer_#");
        lv_obj_set_name(screen_dimmer, "screen_dimmer");
        lv_obj_set_flex_flow(screen_dimmer, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_dimmer, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_dimmer, false);

        lv_obj_add_style(screen_dimmer, &style_scr, 0);
        lv_obj_add_style(screen_dimmer, &style_scr_dark, 0);
        screen_dimmer_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_dimmer_screen_dimmer_style_enabled_cb, screen_dimmer, NULL);
        lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%s", (int)(lv_subject_get_int(subject_living_pct)), "%");
        lv_obj_t * top_bar_0 = top_bar_create(screen_dimmer, "Living Room", eval_buf_1);
        lv_subject_add_observer_obj(subject_living_pct, screen_dimmer_top_bar_0_right_tag_binding_cb, top_bar_0, NULL);

        lv_obj_t * lv_label_0 = lv_label_create(screen_dimmer);
        lv_subject_add_observer_obj(subject_living_pct, screen_dimmer_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_add_style(lv_label_0, &style_txt_hero, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        screen_dimmer_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_dimmer_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * split_curtain_dimmer_0 = split_curtain_dimmer_create(screen_dimmer, subject_living_pct);
        lv_subject_add_observer_obj(subject_living_kelvin, screen_dimmer_split_curtain_dimmer_0_kelvin_variant_binding_cb, split_curtain_dimmer_0, NULL);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_dimmer);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_0, "2200K", lv_subject_get_int(subject_living_kelvin) == 0 ? "jet" : "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_living_kelvin, screen_dimmer_pill_button_0_tone_binding_cb, pill_button_0, NULL);
        lv_obj_add_event_cb(pill_button_0, screen_dimmer_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_0, "2700K", lv_subject_get_int(subject_living_kelvin) == 1 ? "jet" : "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_living_kelvin, screen_dimmer_pill_button_1_tone_binding_cb, pill_button_1, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_dimmer_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_0, "4000K", lv_subject_get_int(subject_living_kelvin) == 2 ? "jet" : "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_living_kelvin, screen_dimmer_pill_button_2_tone_binding_cb, pill_button_2, NULL);
        lv_obj_add_event_cb(pill_button_2, screen_dimmer_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_3 = pill_button_create(lv_obj_0, "6500K", lv_subject_get_int(subject_living_kelvin) == 3 ? "jet" : "ghost");
        pill_button_set_size(pill_button_3, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_living_kelvin, screen_dimmer_pill_button_3_tone_binding_cb, pill_button_3, NULL);
        lv_obj_add_event_cb(pill_button_3, screen_dimmer_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        emerald_switch_create(screen_dimmer, "Master Ceiling Light", "Matter / Tuya Dimmer", subject_living_on);

        nav_strip_create(screen_dimmer);

        the_root = screen_dimmer;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_dimmer_screen_dimmer_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_dimmer_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_dimmer_top_bar_0_right_tag_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%s", (int)(lv_subject_get_int(subject_living_pct)), "%");
    top_bar_set_right_tag(obj, eval_buf_1);
}

static void screen_dimmer_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%s", (int)(lv_subject_get_int(subject_living_pct)), "%");
    lv_label_set_text(obj, eval_buf_1);
}

static void screen_dimmer_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_dimmer_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_dimmer_split_curtain_dimmer_0_kelvin_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    split_curtain_dimmer_set_kelvin(obj, lv_subject_get_int(subject_living_kelvin) == 0 ? SPLIT_CURTAIN_DIMMER_KELVIN_CANDLE : lv_subject_get_int(subject_living_kelvin) == 2 ? SPLIT_CURTAIN_DIMMER_KELVIN_DAY : (lv_subject_get_int(subject_living_kelvin) == 3 ? SPLIT_CURTAIN_DIMMER_KELVIN_CRISP : SPLIT_CURTAIN_DIMMER_KELVIN_WARM));
}

static void screen_dimmer_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_living_kelvin) == 0 ? "jet" : "ghost");
}

static void screen_dimmer_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_living_kelvin, 0);
}

static void screen_dimmer_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_living_kelvin) == 1 ? "jet" : "ghost");
}

static void screen_dimmer_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_living_kelvin, 1);
}

static void screen_dimmer_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_living_kelvin) == 2 ? "jet" : "ghost");
}

static void screen_dimmer_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_living_kelvin, 2);
}

static void screen_dimmer_pill_button_3_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_living_kelvin) == 3 ? "jet" : "ghost");
}

static void screen_dimmer_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_living_kelvin, 3);
}

