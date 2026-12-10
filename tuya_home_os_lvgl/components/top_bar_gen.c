/**
 * @file top_bar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "top_bar_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/* A string subject needs a value buffer and a previous-value
 * buffer per instance. Mirrors LV_XML_INSTANCE_STRING_LEN in the runtime. */
#ifndef TOP_BAR_STRING_LEN
    #define TOP_BAR_STRING_LEN 256
#endif

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * right_tag;
    char right_tag_buf[TOP_BAR_STRING_LEN];
    char right_tag_prev_buf[TOP_BAR_STRING_LEN];
} top_bar_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t top_bar_get_instance_event;
static void top_bar_get_instance_cb(lv_event_t * e);
static top_bar_t * top_bar_get_instance(lv_obj_t * obj);
static void top_bar_destroy_instance(top_bar_t * inst);
static void top_bar_delete_cb(lv_event_t * e);
static lv_style_t * top_bar_style_subtle_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * top_bar_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void top_bar_lv_button_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void top_bar_lv_image_0_style_image_recolor_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void top_bar_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void top_bar_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void top_bar_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * top_bar_create(lv_obj_t * parent, const char * title, const char * right_tag)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(top_bar_get_instance_event == 0) top_bar_get_instance_event = lv_event_register_id();
    top_bar_t * inst = lv_malloc(sizeof(top_bar_t));
    lv_memzero(inst, sizeof(top_bar_t));
    inst->right_tag = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->right_tag, inst->right_tag_buf, inst->right_tag_prev_buf, TOP_BAR_STRING_LEN);
    lv_subject_set_string(inst->right_tag, right_tag);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "top_bar_#");
        lv_obj_add_event_cb(lv_obj_0, top_bar_get_instance_cb, top_bar_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 48);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_0);
        lv_obj_set_width(lv_button_0, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_button_0, 40);
        lv_obj_set_style_bg_color(lv_button_0, COL_SUBTLE_LIGHT, 0);
        lv_obj_set_style_bg_opa(lv_button_0, (255 * 100 / 100), 0);
        lv_obj_set_style_radius(lv_button_0, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_button_0, 1, 0);
        lv_obj_set_style_border_color(lv_button_0, COL_BORDER_LIGHT, 0);
        lv_obj_set_style_pad_all(lv_button_0, 0, 0);
        lv_obj_set_style_pad_left(lv_button_0, 8, 0);
        lv_obj_set_style_pad_right(lv_button_0, 10, 0);
        lv_obj_set_flex_flow(lv_button_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_button_0, 4, 0);
        lv_obj_add_style(lv_button_0, &style_subtle_dark, 0);
        top_bar_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, top_bar_lv_button_0_style_enabled_cb, lv_button_0, NULL);
        lv_obj_add_style(lv_button_0, &style_pill_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(lv_button_0, &style_press, LV_STATE_PRESSED);
        lv_obj_add_screen_load_event(lv_button_0, LV_EVENT_CLICKED, screen_home, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 220, 0);
        lv_obj_t * lv_image_0 = lv_image_create(lv_button_0);
        lv_image_set_src(lv_image_0, icon_back);
        lv_obj_set_width(lv_image_0, 16);
        lv_obj_set_height(lv_image_0, 16);
        lv_obj_set_style_image_recolor_opa(lv_image_0, (255 * 100 / 100), 0);
        lv_subject_add_observer_obj(subject_theme_dark, top_bar_lv_image_0_style_image_recolor_binding_cb, lv_image_0, NULL);

        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, "Home");
        lv_obj_add_style(lv_label_0, &style_txt_body, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        top_bar_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, top_bar_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, title);
        lv_obj_add_style(lv_label_1, &style_txt_body, 0);
        lv_obj_add_style(lv_label_1, &style_txt_dark, 0);
        top_bar_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, top_bar_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(inst->right_tag, top_bar_lv_label_2_text_binding_cb, lv_label_2, inst);
        lv_obj_add_style(lv_label_2, &style_txt_cobalt, 0);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, top_bar_delete_cb, LV_EVENT_DELETE, inst);
    else top_bar_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void top_bar_set_right_tag(lv_obj_t * obj, const char * right_tag)
{
    top_bar_t * inst = top_bar_get_instance(obj);
    if(inst) lv_subject_set_string(inst->right_tag, right_tag);
}

const char * top_bar_get_right_tag(lv_obj_t * obj)
{
    top_bar_t * inst = top_bar_get_instance(obj);
    return inst ? lv_subject_get_string(inst->right_tag) : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void top_bar_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static top_bar_t * top_bar_get_instance(lv_obj_t * obj)
{
    top_bar_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, top_bar_get_instance_event, &inst);
    }
    return inst;
}

static void top_bar_destroy_instance(top_bar_t * inst)
{
    lv_subject_delete(inst->right_tag);
    lv_free(inst);
}

static void top_bar_delete_cb(lv_event_t * e)
{
    top_bar_destroy_instance(lv_event_get_user_data(e));
}

static void top_bar_lv_button_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, top_bar_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void top_bar_lv_image_0_style_image_recolor_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_image_recolor(obj, lv_subject_get_int(subject_theme_dark) == 1 ? lv_color_hex(0xF5F5F7) : lv_color_hex(0x111113), 0);
}

static void top_bar_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, top_bar_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void top_bar_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, top_bar_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void top_bar_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    top_bar_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(inst->right_tag));
}

