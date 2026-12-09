/**
 * @file screen_climate_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_climate_gen.h"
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

static lv_style_t * screen_climate_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_climate_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_climate_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_climate_screen_climate_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_climate_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_climate_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_climate_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_climate_set_subject_cb(lv_event_t * e);
static void screen_climate_set_subject_cb_2(lv_event_t * e);
static void screen_climate_lv_obj_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_climate_lv_label_3_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_climate_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_climate` is already initialized as a permanent screen. Returning with no change.");
        return screen_climate;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_climate = screen_climate;
        lv_obj_set_name_static(screen_climate, "screen_climate_#");
        lv_obj_set_name(screen_climate, "screen_climate");
        lv_obj_set_flex_flow(screen_climate, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_climate, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_climate, false);

        lv_obj_add_style(screen_climate, &style_scr, 0);
        lv_obj_add_style(screen_climate, &style_scr_dark, 0);
        screen_climate_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_climate_screen_climate_style_enabled_cb, screen_climate, NULL);
        top_bar_create(screen_climate, "Climate", "46% RH");

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_climate);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 276);
        lv_obj_set_style_clip_corner(lv_obj_0, true, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        screen_climate_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_climate_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * bayer_wallpaper_0 = bayer_wallpaper_create(lv_obj_0);
        bayer_wallpaper_set_pattern(bayer_wallpaper_0, BAYER_WALLPAPER_PATTERN_PERIWINKLE_WAVE);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 16, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "TARGET TEMPERATURE");
        lv_obj_add_style(lv_label_0, &style_txt_cobalt, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_climate_temp10, screen_climate_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_add_style(lv_label_1, &style_txt_hero, 0);
        lv_obj_add_style(lv_label_1, &style_txt_dark, 0);
        screen_climate_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_climate_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_2, 16, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_2, " - 0.5 ", "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_MD);
        lv_obj_add_event_cb(pill_button_0, screen_climate_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_2, " + 0.5 ", "jet");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_MD);
        lv_obj_add_event_cb(pill_button_1, screen_climate_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_3 = lv_obj_create(screen_climate);
        lv_obj_set_width(lv_obj_3, lv_pct(100));
        lv_obj_set_height(lv_obj_3, 112);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_all(lv_obj_3, 8, 0);
        lv_obj_set_style_pad_row(lv_obj_3, 4, 0);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &style_card, 0);
        lv_obj_add_style(lv_obj_3, &style_card_dark, 0);
        screen_climate_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_climate_lv_obj_3_style_enabled_cb, lv_obj_3, NULL);
        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_3);
        lv_obj_set_width(lv_obj_4, lv_pct(100));
        lv_obj_set_height(lv_obj_4, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_4, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_add_style(lv_obj_4, &style_clean, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_2, "24H TREND");
        lv_obj_add_style(lv_label_2, &style_txt_cobalt, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_4);
        lv_subject_add_observer_obj(subject_climate_temp10, screen_climate_lv_label_3_text_binding_cb, lv_label_3, NULL);
        lv_obj_add_style(lv_label_3, &style_txt_muted, 0);

        lv_obj_t * lv_chart_0 = lv_chart_create(lv_obj_3);
        lv_obj_set_width(lv_chart_0, lv_pct(100));
        lv_obj_set_height(lv_chart_0, 64);
        lv_chart_set_type(lv_chart_0, LV_CHART_TYPE_LINE);
        lv_chart_set_point_count(lv_chart_0, 12);
        lv_chart_set_hor_div_line_count(lv_chart_0, 3);
        lv_chart_set_ver_div_line_count(lv_chart_0, 0);
        lv_obj_set_style_bg_opa(lv_chart_0, 0, 0);
        lv_obj_set_style_border_width(lv_chart_0, 0, 0);
        lv_obj_set_style_pad_all(lv_chart_0, 0, 0);
        lv_obj_set_style_pad_bottom(lv_chart_0, 4, 0);
        lv_obj_add_style(lv_chart_0, &style_clean, 0);
        lv_chart_series_t * lv_chart_series_0 = lv_chart_add_series(lv_chart_0, lv_color_hex(0x6E82FF), LV_CHART_AXIS_PRIMARY_Y);
        static const int32_t lv_chart_0_values_0[] = {20, 21, 19, 22, 23, 24, 23, 22, 23, 24, 25, 24};
        lv_chart_set_series_values(lv_chart_0, lv_chart_series_0, lv_chart_0_values_0, 12);
        lv_chart_set_axis_min_value(lv_chart_0, LV_CHART_AXIS_PRIMARY_Y, 16);
        lv_chart_set_axis_max_value(lv_chart_0, LV_CHART_AXIS_PRIMARY_Y, 30);

        lv_obj_t * lv_scale_0 = lv_scale_create(lv_obj_3);
        lv_obj_set_width(lv_scale_0, lv_pct(100));
        lv_obj_set_height(lv_scale_0, 16);
        lv_scale_set_mode(lv_scale_0, LV_SCALE_MODE_HORIZONTAL_BOTTOM);
        lv_scale_set_total_tick_count(lv_scale_0, 5);
        lv_scale_set_major_tick_every(lv_scale_0, 1);
        lv_scale_set_label_show(lv_scale_0, true);
        static const char *lv_scale_0_text_src_0[] = {"00", "06", "12", "18", "24", NULL};
        lv_scale_set_text_src(lv_scale_0, lv_scale_0_text_src_0);
        lv_obj_set_style_line_width(lv_scale_0, 1, 0);
        lv_obj_set_style_line_color(lv_scale_0, COL_BORDER_LIGHT, 0);
        lv_obj_set_style_text_font(lv_scale_0, font_micro, LV_PART_INDICATOR);
        lv_obj_set_style_text_color(lv_scale_0, COL_MUTED_LIGHT, LV_PART_INDICATOR);

        the_root = screen_climate;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_climate_screen_climate_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_climate_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_climate_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_climate_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_climate_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%s%d%s", (int)((lv_subject_get_int(subject_climate_temp10) / 10)), ".", (int)((lv_subject_get_int(subject_climate_temp10) % 10)), "C");
    lv_label_set_text(obj, eval_buf_1);
}

static void screen_climate_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_climate_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_climate_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_climate_temp10, lv_subject_get_int(subject_climate_temp10) - 5);
}

static void screen_climate_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_climate_temp10, lv_subject_get_int(subject_climate_temp10) + 5);
}

static void screen_climate_lv_obj_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_climate_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_climate_lv_label_3_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%d%s%d%s", "NOW ", (int)((lv_subject_get_int(subject_climate_temp10) / 10)), ".", (int)((lv_subject_get_int(subject_climate_temp10) % 10)), "C");
    lv_label_set_text(obj, eval_buf_1);
}

