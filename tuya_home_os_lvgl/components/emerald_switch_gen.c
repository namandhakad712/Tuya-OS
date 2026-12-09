/**
 * @file emerald_switch_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "emerald_switch_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop type="subject">: owned by the caller, stored, never deleted */
    lv_subject_t * target;
} emerald_switch_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void emerald_switch_destroy_instance(emerald_switch_t * inst);
static void emerald_switch_delete_cb(lv_event_t * e);
static lv_style_t * emerald_switch_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * emerald_switch_style_txt_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * emerald_switch_style_txt_sub_dark_ref; /* set in create(), read by a binding callback */
static void emerald_switch_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void emerald_switch_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void emerald_switch_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void emerald_switch_lv_switch_0_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void emerald_switch_set_subject_cb(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * emerald_switch_create(lv_obj_t * parent, const char * title, const char * subtitle, lv_subject_t * target)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    emerald_switch_t * inst = lv_malloc(sizeof(emerald_switch_t));
    lv_memzero(inst, sizeof(emerald_switch_t));
    inst->target = target;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "emerald_switch_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        emerald_switch_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, emerald_switch_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_1, 2, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, title);
        lv_obj_add_style(lv_label_0, &style_txt_body, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        emerald_switch_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, emerald_switch_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, subtitle);
        lv_obj_set_hidden(lv_label_1, lv_streq(subtitle, ""));
        lv_obj_add_style(lv_label_1, &style_txt_sub, 0);
        lv_obj_add_style(lv_label_1, &style_txt_sub_dark, 0);
        emerald_switch_style_txt_sub_dark_ref = &style_txt_sub_dark;
        lv_subject_add_observer_obj(subject_theme_dark, emerald_switch_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        lv_obj_t * lv_switch_0 = lv_switch_create(lv_obj_0);
        lv_obj_set_width(lv_switch_0, 42);
        lv_obj_set_height(lv_switch_0, 22);
        lv_subject_add_observer_obj(inst->target, emerald_switch_lv_switch_0_checked_binding_cb, lv_switch_0, inst);
        lv_obj_set_style_bg_color(lv_switch_0, lv_color_hex(0xCECEC5), 0);
        lv_obj_set_style_bg_color(lv_switch_0, COL_EMERALD, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_set_style_bg_color(lv_switch_0, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
        lv_obj_add_event_cb(lv_switch_0, emerald_switch_set_subject_cb, LV_EVENT_CLICKED, inst);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, emerald_switch_delete_cb, LV_EVENT_DELETE, inst);
    else emerald_switch_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void emerald_switch_destroy_instance(emerald_switch_t * inst)
{
    lv_free(inst);
}

static void emerald_switch_delete_cb(lv_event_t * e)
{
    emerald_switch_destroy_instance(lv_event_get_user_data(e));
}

static void emerald_switch_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, emerald_switch_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void emerald_switch_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, emerald_switch_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void emerald_switch_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, emerald_switch_style_txt_sub_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void emerald_switch_lv_switch_0_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    emerald_switch_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_checked(obj, lv_subject_get_int(inst->target) == 1);
}

static void emerald_switch_set_subject_cb(lv_event_t * e)
{
    emerald_switch_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(inst->target, !lv_subject_get_int(inst->target));
}

