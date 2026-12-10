/**
 * @file screen_calc_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_calc_gen.h"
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

static lv_style_t * screen_calc_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_calc_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_calc_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_calc_screen_calc_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_calc_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_calc_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_calc_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_calc_set_subject_cb(lv_event_t * e);
static void screen_calc_set_subject_cb_2(lv_event_t * e);
static void screen_calc_set_subject_cb_3(lv_event_t * e);
static void screen_calc_set_subject_cb_4(lv_event_t * e);
static void screen_calc_set_subject_cb_5(lv_event_t * e);
static void screen_calc_set_subject_cb_6(lv_event_t * e);
static void screen_calc_set_subject_cb_7(lv_event_t * e);
static void screen_calc_set_subject_cb_8(lv_event_t * e);
static void screen_calc_set_subject_cb_9(lv_event_t * e);
static void screen_calc_set_subject_cb_10(lv_event_t * e);
static void screen_calc_set_subject_cb_11(lv_event_t * e);
static void screen_calc_set_subject_cb_12(lv_event_t * e);
static void screen_calc_set_subject_cb_13(lv_event_t * e);
static void screen_calc_set_subject_cb_14(lv_event_t * e);
static void screen_calc_set_subject_cb_15(lv_event_t * e);
static void screen_calc_set_subject_cb_16(lv_event_t * e);
static void screen_calc_set_subject_cb_17(lv_event_t * e);
static void screen_calc_set_subject_cb_18(lv_event_t * e);
static void screen_calc_set_subject_cb_19(lv_event_t * e);
static void screen_calc_set_subject_cb_20(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_calc_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_calc` is already initialized as a permanent screen. Returning with no change.");
        return screen_calc;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_calc = screen_calc;
        lv_obj_set_name_static(screen_calc, "screen_calc_#");
        lv_obj_set_name(screen_calc, "screen_calc");
        lv_obj_set_flex_flow(screen_calc, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_calc, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_calc, false);

        lv_obj_add_style(screen_calc, &style_scr, 0);
        lv_obj_add_style(screen_calc, &style_scr_dark, 0);
        screen_calc_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_calc_screen_calc_style_enabled_cb, screen_calc, NULL);
        top_bar_create(screen_calc, "Calculator", "BRAUN");

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_calc);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 84);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 12, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        screen_calc_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_calc_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_0, subject_calc_expr, NULL);
        lv_obj_add_style(lv_label_0, &style_txt_stat, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        screen_calc_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_calc_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_calc_display, screen_calc_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_add_style(lv_label_1, &style_txt_sub, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(screen_calc);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 288);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_track_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * calc_key_0 = calc_key_create(lv_obj_1, "C");
        calc_key_set_kind(calc_key_0, CALC_KEY_KIND_OP);
        lv_obj_add_event_cb(calc_key_0, screen_calc_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_1 = calc_key_create(lv_obj_1, "(");
        calc_key_set_kind(calc_key_1, CALC_KEY_KIND_OP);
        lv_obj_add_event_cb(calc_key_1, screen_calc_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_2 = calc_key_create(lv_obj_1, ")");
        calc_key_set_kind(calc_key_2, CALC_KEY_KIND_OP);
        lv_obj_add_event_cb(calc_key_2, screen_calc_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_3 = calc_key_create(lv_obj_1, "/");
        calc_key_set_kind(calc_key_3, CALC_KEY_KIND_OP);
        lv_obj_add_event_cb(calc_key_3, screen_calc_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_4 = calc_key_create(lv_obj_1, "7");
        calc_key_set_kind(calc_key_4, CALC_KEY_KIND_NUM);
        lv_obj_add_event_cb(calc_key_4, screen_calc_set_subject_cb_5, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_5 = calc_key_create(lv_obj_1, "8");
        calc_key_set_kind(calc_key_5, CALC_KEY_KIND_NUM);
        lv_obj_add_event_cb(calc_key_5, screen_calc_set_subject_cb_6, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_6 = calc_key_create(lv_obj_1, "9");
        calc_key_set_kind(calc_key_6, CALC_KEY_KIND_NUM);
        lv_obj_add_event_cb(calc_key_6, screen_calc_set_subject_cb_7, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_7 = calc_key_create(lv_obj_1, "x");
        calc_key_set_kind(calc_key_7, CALC_KEY_KIND_OP);
        lv_obj_add_event_cb(calc_key_7, screen_calc_set_subject_cb_8, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_8 = calc_key_create(lv_obj_1, "4");
        calc_key_set_kind(calc_key_8, CALC_KEY_KIND_NUM);
        lv_obj_add_event_cb(calc_key_8, screen_calc_set_subject_cb_9, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_9 = calc_key_create(lv_obj_1, "5");
        calc_key_set_kind(calc_key_9, CALC_KEY_KIND_NUM);
        lv_obj_add_event_cb(calc_key_9, screen_calc_set_subject_cb_10, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_10 = calc_key_create(lv_obj_1, "6");
        calc_key_set_kind(calc_key_10, CALC_KEY_KIND_NUM);
        lv_obj_add_event_cb(calc_key_10, screen_calc_set_subject_cb_11, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_11 = calc_key_create(lv_obj_1, "-");
        calc_key_set_kind(calc_key_11, CALC_KEY_KIND_OP);
        lv_obj_add_event_cb(calc_key_11, screen_calc_set_subject_cb_12, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_12 = calc_key_create(lv_obj_1, "1");
        calc_key_set_kind(calc_key_12, CALC_KEY_KIND_NUM);
        lv_obj_add_event_cb(calc_key_12, screen_calc_set_subject_cb_13, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_13 = calc_key_create(lv_obj_1, "2");
        calc_key_set_kind(calc_key_13, CALC_KEY_KIND_NUM);
        lv_obj_add_event_cb(calc_key_13, screen_calc_set_subject_cb_14, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_14 = calc_key_create(lv_obj_1, "3");
        calc_key_set_kind(calc_key_14, CALC_KEY_KIND_NUM);
        lv_obj_add_event_cb(calc_key_14, screen_calc_set_subject_cb_15, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_15 = calc_key_create(lv_obj_1, "+");
        calc_key_set_kind(calc_key_15, CALC_KEY_KIND_OP);
        lv_obj_add_event_cb(calc_key_15, screen_calc_set_subject_cb_16, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_16 = calc_key_create(lv_obj_1, "0");
        calc_key_set_kind(calc_key_16, CALC_KEY_KIND_NUM);
        lv_obj_add_event_cb(calc_key_16, screen_calc_set_subject_cb_17, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_17 = calc_key_create(lv_obj_1, ".");
        calc_key_set_kind(calc_key_17, CALC_KEY_KIND_NUM);
        lv_obj_add_event_cb(calc_key_17, screen_calc_set_subject_cb_18, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_18 = calc_key_create(lv_obj_1, "DEL");
        calc_key_set_kind(calc_key_18, CALC_KEY_KIND_OP);
        lv_obj_add_event_cb(calc_key_18, screen_calc_set_subject_cb_19, LV_EVENT_CLICKED, NULL);

        lv_obj_t * calc_key_19 = calc_key_create(lv_obj_1, "=");
        calc_key_set_kind(calc_key_19, CALC_KEY_KIND_EQ);
        lv_obj_add_event_cb(calc_key_19, screen_calc_set_subject_cb_20, LV_EVENT_CLICKED, NULL);

        the_root = screen_calc;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_calc_screen_calc_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_calc_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_calc_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_calc_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_calc_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_calc_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_calc_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", "= ", lv_subject_get_string(subject_calc_display));
    lv_label_set_text(obj, eval_buf_1);
}

static void screen_calc_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_string(subject_calc_expr, "0");
}

static void screen_calc_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "(");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), ")");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "/");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "7");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "8");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "9");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "*");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_9(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "4");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_10(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "5");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_11(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "6");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_12(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "-");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_13(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "1");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_14(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "2");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_15(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "3");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_16(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "+");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_17(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), "0");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_18(lv_event_t * e)
{
    LV_UNUSED(e);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", lv_subject_get_string(subject_calc_expr), ".");
    lv_subject_set_string(subject_calc_expr, eval_buf_1);
}

static void screen_calc_set_subject_cb_19(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_string(subject_calc_expr, "0");
}

static void screen_calc_set_subject_cb_20(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_string(subject_calc_expr, lv_subject_get_string(subject_calc_display));
}

