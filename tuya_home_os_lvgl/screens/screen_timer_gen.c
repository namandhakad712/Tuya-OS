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
static lv_style_t * screen_timer_style_txt_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_timer_style_txt_caption_dark_ref; /* set in create(), read by a binding callback */
static void screen_timer_screen_timer_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_top_bar_0_right_tag_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_set_subject_cb(lv_event_t * e);
static void screen_timer_set_subject_cb_2(lv_event_t * e);
static void screen_timer_set_subject_cb_3(lv_event_t * e);
static void screen_timer_pill_button_3_label_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_set_subject_cb_4(lv_event_t * e);
static void screen_timer_set_subject_cb_5(lv_event_t * e);
static void screen_timer_set_subject_cb_6(lv_event_t * e);
static void screen_timer_lv_obj_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_lv_obj_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_timer_set_subject_cb_7(lv_event_t * e);
static void screen_timer_set_subject_cb_8(lv_event_t * e);
static void screen_timer_set_subject_cb_9(lv_event_t * e);
static void screen_timer_set_subject_cb_10(lv_event_t * e);
static void screen_timer_set_subject_cb_11(lv_event_t * e);
static void screen_timer_set_subject_cb_12(lv_event_t * e);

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
        lv_obj_t * top_bar_0 = top_bar_create(screen_timer, "Timer", lv_subject_get_int(subject_pomo_running) == 1 ? "RUNNING" : "READY");
        lv_subject_add_observer_obj(subject_pomo_running, screen_timer_top_bar_0_right_tag_binding_cb, top_bar_0, NULL);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_timer);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 250);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        screen_timer_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_timer_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        pomo_dial_arc_create(lv_obj_0, "FOCUS DIAL", " min", subject_pomo_min, 1, 180);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_0, subject_timer_label, NULL);
        lv_obj_set_style_text_letter_space(lv_label_0, -1, 0);
        lv_obj_add_style(lv_label_0, &style_txt_h3, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        screen_timer_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_timer_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_1, "25m", "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_0, screen_timer_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_1, "50m", "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_1, screen_timer_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_1, "Custom", "ghost");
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
        lv_obj_t * pill_button_3 = pill_button_create(lv_obj_2, lv_subject_get_int(subject_pomo_running) == 1 ? "Pause" : "Start", "jet");
        pill_button_set_size(pill_button_3, PILL_BUTTON_SIZE_MD);
        lv_subject_add_observer_obj(subject_pomo_running, screen_timer_pill_button_3_label_binding_cb, pill_button_3, NULL);
        lv_obj_add_event_cb(pill_button_3, screen_timer_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_4 = pill_button_create(lv_obj_2, "Reset", "ghost");
        pill_button_set_size(pill_button_4, PILL_BUTTON_SIZE_MD);
        lv_obj_add_event_cb(pill_button_4, screen_timer_set_subject_cb_5, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_4, screen_timer_set_subject_cb_6, LV_EVENT_CLICKED, NULL);

        matrix_equalizer_create(screen_timer, "Session length", subject_pomo_min);

        lv_obj_t * lv_obj_3 = lv_obj_create(screen_timer);
        lv_obj_set_width(lv_obj_3, lv_pct(100));
        lv_obj_set_height(lv_obj_3, lv_pct(100));
        lv_obj_set_align(lv_obj_3, LV_ALIGN_CENTER);
        lv_obj_set_ignore_layout(lv_obj_3, true);
        lv_obj_set_style_bg_color(lv_obj_3, lv_color_hex(0x050507), 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 70 / 100), 0);
        lv_obj_set_style_pad_all(lv_obj_3, 14, 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);
        lv_subject_add_observer_obj(subject_timer_custom_open, screen_timer_lv_obj_3_hidden_binding_cb, lv_obj_3, NULL);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &style_clean, 0);
        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_3);
        lv_obj_set_width(lv_obj_4, lv_pct(100));
        lv_obj_set_height(lv_obj_4, LV_SIZE_CONTENT);
        lv_obj_set_style_radius(lv_obj_4, 22, 0);
        lv_obj_set_style_border_width(lv_obj_4, 1, 0);
        lv_obj_set_style_border_color(lv_obj_4, COL_BORDER_LIGHT, 0);
        lv_obj_set_style_pad_all(lv_obj_4, 12, 0);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_4, 10, 0);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_add_style(lv_obj_4, &style_card, 0);
        lv_obj_add_style(lv_obj_4, &style_card_dark, 0);
        screen_timer_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_timer_lv_obj_4_style_enabled_cb, lv_obj_4, NULL);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_1, "CUSTOM DURATION");
        lv_obj_add_style(lv_label_1, &style_txt_caption, 0);
        lv_obj_add_style(lv_label_1, &style_txt_caption_dark, 0);
        screen_timer_style_txt_caption_dark_ref = &style_txt_caption_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_timer_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_4);
        lv_obj_set_width(lv_obj_5, lv_pct(100));
        lv_obj_set_height(lv_obj_5, 126);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_5, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_add_style(lv_obj_5, &style_clean, 0);
        lv_obj_t * roll_h = lv_roller_create(lv_obj_5);
        lv_obj_set_name(roll_h, "roll_h");
        lv_obj_set_width(roll_h, 76);
        lv_obj_set_height(roll_h, 120);
        lv_roller_set_options(roll_h, "0\n1\n2\n3", LV_ROLLER_MODE_NORMAL);
        lv_roller_set_visible_row_count(roll_h, 3);
        lv_roller_bind_value(roll_h, subject_timer_h);
        lv_obj_set_style_text_align(roll_h, LV_TEXT_ALIGN_CENTER, 0);

        lv_obj_t * lv_roller_0 = lv_roller_create(lv_obj_5);
        lv_obj_set_width(lv_roller_0, 76);
        lv_obj_set_height(lv_roller_0, 120);
        lv_roller_set_options(lv_roller_0, "0\n1\n2\n3\n4\n5\n6\n7\n8\n9\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23\n24\n25\n26\n27\n28\n29\n30\n31\n32\n33\n34\n35\n36\n37\n38\n39\n40\n41\n42\n43\n44\n45\n46\n47\n48\n49\n50\n51\n52\n53\n54\n55\n56\n57\n58\n59", LV_ROLLER_MODE_NORMAL);
        lv_roller_set_visible_row_count(lv_roller_0, 3);
        lv_roller_bind_value(lv_roller_0, subject_timer_m);
        lv_obj_set_style_text_align(lv_roller_0, LV_TEXT_ALIGN_CENTER, 0);

        lv_obj_t * lv_roller_1 = lv_roller_create(lv_obj_5);
        lv_obj_set_width(lv_roller_1, 76);
        lv_obj_set_height(lv_roller_1, 120);
        lv_roller_set_options(lv_roller_1, "0\n1\n2\n3\n4\n5\n6\n7\n8\n9\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23\n24\n25\n26\n27\n28\n29\n30\n31\n32\n33\n34\n35\n36\n37\n38\n39\n40\n41\n42\n43\n44\n45\n46\n47\n48\n49\n50\n51\n52\n53\n54\n55\n56\n57\n58\n59", LV_ROLLER_MODE_NORMAL);
        lv_roller_set_visible_row_count(lv_roller_1, 3);
        lv_roller_bind_value(lv_roller_1, subject_timer_s);
        lv_obj_set_style_text_align(lv_roller_1, LV_TEXT_ALIGN_CENTER, 0);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_4);
        lv_obj_set_width(lv_obj_6, lv_pct(100));
        lv_obj_set_height(lv_obj_6, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_6, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_6, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_6, false);
        lv_obj_add_style(lv_obj_6, &style_clean, 0);
        lv_obj_t * pill_button_5 = pill_button_create(lv_obj_6, "Cancel", "ghost");
        pill_button_set_size(pill_button_5, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_5, screen_timer_set_subject_cb_7, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_6 = pill_button_create(lv_obj_6, "Set", "jet");
        pill_button_set_size(pill_button_6, PILL_BUTTON_SIZE_SM);
        lv_obj_add_event_cb(pill_button_6, screen_timer_set_subject_cb_8, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_6, screen_timer_set_subject_cb_9, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_6, screen_timer_set_subject_cb_10, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_6, screen_timer_set_subject_cb_11, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(pill_button_6, screen_timer_set_subject_cb_12, LV_EVENT_CLICKED, NULL);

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

static void screen_timer_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_timer_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_timer_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_min, 25);
}

static void screen_timer_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_min, 50);
}

static void screen_timer_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_timer_custom_open, 1);
}

static void screen_timer_pill_button_3_label_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_label(obj, lv_subject_get_int(subject_pomo_running) == 1 ? "Pause" : "Start");
}

static void screen_timer_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_running, !lv_subject_get_int(subject_pomo_running));
}

static void screen_timer_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_running, 0);
}

static void screen_timer_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_timer_remain, lv_subject_get_int(subject_timer_total));
}

static void screen_timer_lv_obj_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timer_custom_open) == 0);
}

static void screen_timer_lv_obj_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_timer_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_timer_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_timer_style_txt_caption_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_timer_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_timer_custom_open, 0);
}

static void screen_timer_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_timer_total, lv_subject_get_int(subject_timer_h) * 3600 + lv_subject_get_int(subject_timer_m) * 60 + lv_subject_get_int(subject_timer_s));
}

static void screen_timer_set_subject_cb_9(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_timer_remain, lv_subject_get_int(subject_timer_h) * 3600 + lv_subject_get_int(subject_timer_m) * 60 + lv_subject_get_int(subject_timer_s));
}

static void screen_timer_set_subject_cb_10(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_min, lv_subject_get_int(subject_timer_h) * 60 + lv_subject_get_int(subject_timer_m));
}

static void screen_timer_set_subject_cb_11(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_pomo_running, 0);
}

static void screen_timer_set_subject_cb_12(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_timer_custom_open, 0);
}

