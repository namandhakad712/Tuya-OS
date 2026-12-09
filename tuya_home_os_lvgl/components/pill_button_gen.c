/**
 * @file pill_button_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "pill_button_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/* A string subject needs a value buffer and a previous-value
 * buffer per instance. Mirrors LV_XML_INSTANCE_STRING_LEN in the runtime. */
#ifndef PILL_BUTTON_STRING_LEN
    #define PILL_BUTTON_STRING_LEN 256
#endif

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <variant>: the option index, so a binding can follow it */
    lv_subject_t * size;

    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * label;
    char label_buf[PILL_BUTTON_STRING_LEN];
    char label_prev_buf[PILL_BUTTON_STRING_LEN];
    lv_subject_t * tone;
    char tone_buf[PILL_BUTTON_STRING_LEN];
    char tone_prev_buf[PILL_BUTTON_STRING_LEN];
} pill_button_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t pill_button_get_instance_event;
static void pill_button_get_instance_cb(lv_event_t * e);
static pill_button_t * pill_button_get_instance(lv_obj_t * obj);
static void pill_button_destroy_instance(pill_button_t * inst);
static void pill_button_delete_cb(lv_event_t * e);
static lv_style_t * pill_button_style_pill_jet_ref; /* set in create(), read by a binding callback */
static lv_style_t * pill_button_style_pill_jet_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * pill_button_style_pill_ghost_ref; /* set in create(), read by a binding callback */
static lv_style_t * pill_button_style_pill_ghost_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * pill_button_style_pill_cobalt_ref; /* set in create(), read by a binding callback */
static lv_style_t * pill_button_style_pill_coral_ref; /* set in create(), read by a binding callback */
static lv_style_t * pill_button_label_ghost_ref; /* set in create(), read by a binding callback */
static lv_style_t * pill_button_label_ghost_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * pill_button_label_jet_dark_ref; /* set in create(), read by a binding callback */
static void pill_button_lv_button_0_height_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_button_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_button_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_button_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_button_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_button_0_style_enabled_cb_5(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_button_0_style_enabled_cb_6(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_label_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_label_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * pill_button_create(lv_obj_t * parent, const char * label, const char * tone)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t label_base;
    static lv_style_t label_ghost;
    static lv_style_t label_ghost_dark;
    static lv_style_t label_jet_dark;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&label_base);
        lv_style_init(&label_ghost);
        lv_style_init(&label_ghost_dark);
        lv_style_init(&label_jet_dark);

        lv_style_set_text_color(&label_base, lv_color_hex(0xFFFFFF));
        lv_style_set_text_color(&label_ghost, lv_color_hex(0x111113));
        lv_style_set_text_color(&label_ghost_dark, lv_color_hex(0xF5F5F7));
        lv_style_set_text_color(&label_jet_dark, lv_color_hex(0x09090B));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(pill_button_get_instance_event == 0) pill_button_get_instance_event = lv_event_register_id();
    pill_button_t * inst = lv_malloc(sizeof(pill_button_t));
    lv_memzero(inst, sizeof(pill_button_t));
    inst->size = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->size, PILL_BUTTON_SIZE_MD);
    inst->label = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->label, inst->label_buf, inst->label_prev_buf, PILL_BUTTON_STRING_LEN);
    lv_subject_set_string(inst->label, label);
    inst->tone = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->tone, inst->tone_buf, inst->tone_prev_buf, PILL_BUTTON_STRING_LEN);
    lv_subject_set_string(inst->tone, tone);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "pill_button_#");
        lv_obj_add_event_cb(lv_button_0, pill_button_get_instance_cb, pill_button_get_instance_event, inst);
        lv_obj_set_width(lv_button_0, LV_SIZE_CONTENT);
        lv_subject_add_observer_obj(inst->size, pill_button_lv_button_0_height_binding_cb, lv_button_0, inst);
        lv_obj_set_flex_flow(lv_button_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);

        lv_obj_add_style(lv_button_0, &style_pill_jet, 0);
        pill_button_style_pill_jet_ref = &style_pill_jet;
        lv_subject_add_observer_obj(inst->tone, pill_button_lv_button_0_style_enabled_cb, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_jet_dark, 0);
        pill_button_style_pill_jet_dark_ref = &style_pill_jet_dark;
        lv_subject_add_observer_obj(inst->tone, pill_button_lv_button_0_style_enabled_cb_2, lv_button_0, inst);
        lv_subject_add_observer_obj(subject_theme_dark, pill_button_lv_button_0_style_enabled_cb_2, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_ghost, 0);
        pill_button_style_pill_ghost_ref = &style_pill_ghost;
        lv_subject_add_observer_obj(inst->tone, pill_button_lv_button_0_style_enabled_cb_3, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_ghost_dark, 0);
        pill_button_style_pill_ghost_dark_ref = &style_pill_ghost_dark;
        lv_subject_add_observer_obj(inst->tone, pill_button_lv_button_0_style_enabled_cb_4, lv_button_0, inst);
        lv_subject_add_observer_obj(subject_theme_dark, pill_button_lv_button_0_style_enabled_cb_4, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_cobalt, 0);
        pill_button_style_pill_cobalt_ref = &style_pill_cobalt;
        lv_subject_add_observer_obj(inst->tone, pill_button_lv_button_0_style_enabled_cb_5, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_coral, 0);
        pill_button_style_pill_coral_ref = &style_pill_coral;
        lv_subject_add_observer_obj(inst->tone, pill_button_lv_button_0_style_enabled_cb_6, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(lv_button_0, &style_press, LV_STATE_PRESSED);
        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_subject_add_observer_obj(inst->label, pill_button_lv_label_0_text_binding_cb, lv_label_0, inst);
        lv_obj_set_style_text_font(lv_label_0, font_micro, 0);
        lv_obj_add_style(lv_label_0, &label_base, 0);
        lv_obj_add_style(lv_label_0, &label_ghost, 0);
        pill_button_label_ghost_ref = &label_ghost;
        lv_subject_add_observer_obj(inst->tone, pill_button_lv_label_0_style_enabled_cb, lv_label_0, inst);
        lv_obj_add_style(lv_label_0, &label_ghost_dark, 0);
        pill_button_label_ghost_dark_ref = &label_ghost_dark;
        lv_subject_add_observer_obj(inst->tone, pill_button_lv_label_0_style_enabled_cb_2, lv_label_0, inst);
        lv_subject_add_observer_obj(subject_theme_dark, pill_button_lv_label_0_style_enabled_cb_2, lv_label_0, inst);
        lv_obj_add_style(lv_label_0, &label_jet_dark, 0);
        pill_button_label_jet_dark_ref = &label_jet_dark;
        lv_subject_add_observer_obj(inst->tone, pill_button_lv_label_0_style_enabled_cb_3, lv_label_0, inst);
        lv_subject_add_observer_obj(subject_theme_dark, pill_button_lv_label_0_style_enabled_cb_3, lv_label_0, inst);

        the_root = lv_button_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, pill_button_delete_cb, LV_EVENT_DELETE, inst);
    else pill_button_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void pill_button_set_size(lv_obj_t * obj, pill_button_size_t size)
{
    pill_button_t * inst = pill_button_get_instance(obj);
    if(inst) lv_subject_set_int(inst->size, size);
}

pill_button_size_t pill_button_get_size(lv_obj_t * obj)
{
    pill_button_t * inst = pill_button_get_instance(obj);
    return inst ? (pill_button_size_t)lv_subject_get_int(inst->size) : (pill_button_size_t)0;
}

void pill_button_set_label(lv_obj_t * obj, const char * label)
{
    pill_button_t * inst = pill_button_get_instance(obj);
    if(inst) lv_subject_set_string(inst->label, label);
}

const char * pill_button_get_label(lv_obj_t * obj)
{
    pill_button_t * inst = pill_button_get_instance(obj);
    return inst ? lv_subject_get_string(inst->label) : NULL;
}

void pill_button_set_tone(lv_obj_t * obj, const char * tone)
{
    pill_button_t * inst = pill_button_get_instance(obj);
    if(inst) lv_subject_set_string(inst->tone, tone);
}

const char * pill_button_get_tone(lv_obj_t * obj)
{
    pill_button_t * inst = pill_button_get_instance(obj);
    return inst ? lv_subject_get_string(inst->tone) : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void pill_button_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static pill_button_t * pill_button_get_instance(lv_obj_t * obj)
{
    pill_button_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, pill_button_get_instance_event, &inst);
    }
    return inst;
}

static void pill_button_destroy_instance(pill_button_t * inst)
{
    lv_subject_delete(inst->size);
    lv_subject_delete(inst->label);
    lv_subject_delete(inst->tone);
    lv_free(inst);
}

static void pill_button_delete_cb(lv_event_t * e)
{
    pill_button_destroy_instance(lv_event_get_user_data(e));
}

static void pill_button_lv_button_0_height_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_height(obj, lv_subject_get_int(inst->size) == PILL_BUTTON_SIZE_SM ? 26 : 34);
}

static void pill_button_lv_button_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pill_button_style_pill_jet_ref, 0, lv_streq(lv_subject_get_string(inst->tone), "jet"));
}

static void pill_button_lv_button_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pill_button_style_pill_jet_dark_ref, 0, lv_streq(lv_subject_get_string(inst->tone), "jet") && lv_subject_get_int(subject_theme_dark) == 1);
}

static void pill_button_lv_button_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pill_button_style_pill_ghost_ref, 0, lv_streq(lv_subject_get_string(inst->tone), "ghost"));
}

static void pill_button_lv_button_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pill_button_style_pill_ghost_dark_ref, 0, lv_streq(lv_subject_get_string(inst->tone), "ghost") && lv_subject_get_int(subject_theme_dark) == 1);
}

static void pill_button_lv_button_0_style_enabled_cb_5(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pill_button_style_pill_cobalt_ref, 0, lv_streq(lv_subject_get_string(inst->tone), "cobalt"));
}

static void pill_button_lv_button_0_style_enabled_cb_6(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pill_button_style_pill_coral_ref, 0, lv_streq(lv_subject_get_string(inst->tone), "coral"));
}

static void pill_button_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(inst->label));
}

static void pill_button_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pill_button_label_ghost_ref, 0, lv_streq(lv_subject_get_string(inst->tone), "ghost"));
}

static void pill_button_lv_label_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pill_button_label_ghost_dark_ref, 0, lv_streq(lv_subject_get_string(inst->tone), "ghost") && lv_subject_get_int(subject_theme_dark) == 1);
}

static void pill_button_lv_label_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pill_button_label_jet_dark_ref, 0, lv_streq(lv_subject_get_string(inst->tone), "jet") && lv_subject_get_int(subject_theme_dark) == 1);
}

