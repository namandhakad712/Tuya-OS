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

    /* A plain <prop> a binding froze. The runtime inlines it, because it
     * re-parses the view per instance; the generator compiles once, so the value
     * is kept here and read back in the callback. A plain field, not a subject:
     * nothing ever notifies on it. */
    char * tone_snapshot;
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
static lv_style_t * pill_button_style_pill_jet_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * pill_button_style_pill_ghost_dark_ref; /* set in create(), read by a binding callback */
static void pill_button_lv_button_0_height_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_button_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_button_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pill_button_lv_label_0_style_text_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * pill_button_create(lv_obj_t * parent, const char * label, const char * tone)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(pill_button_get_instance_event == 0) pill_button_get_instance_event = lv_event_register_id();
    pill_button_t * inst = lv_malloc(sizeof(pill_button_t));
    lv_memzero(inst, sizeof(pill_button_t));
    inst->size = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->size, PILL_BUTTON_SIZE_MD);
    inst->label = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->label, inst->label_buf, inst->label_prev_buf, PILL_BUTTON_STRING_LEN);
    lv_subject_set_string(inst->label, label);
    inst->tone_snapshot = lv_strdup(tone);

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
        lv_obj_set_style_enabled(lv_button_0, &style_pill_jet, 0, lv_streq(tone, "jet"));
        lv_obj_add_style(lv_button_0, &style_pill_jet_dark, 0);
        pill_button_style_pill_jet_dark_ref = &style_pill_jet_dark;
        lv_subject_add_observer_obj(subject_theme_dark, pill_button_lv_button_0_style_enabled_cb, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_ghost, 0);
        lv_obj_set_style_enabled(lv_button_0, &style_pill_ghost, 0, lv_streq(tone, "ghost"));
        lv_obj_add_style(lv_button_0, &style_pill_ghost_dark, 0);
        pill_button_style_pill_ghost_dark_ref = &style_pill_ghost_dark;
        lv_subject_add_observer_obj(subject_theme_dark, pill_button_lv_button_0_style_enabled_cb_2, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_cobalt, 0);
        lv_obj_set_style_enabled(lv_button_0, &style_pill_cobalt, 0, lv_streq(tone, "cobalt"));
        lv_obj_add_style(lv_button_0, &style_pill_coral, 0);
        lv_obj_set_style_enabled(lv_button_0, &style_pill_coral, 0, lv_streq(tone, "coral"));
        lv_obj_add_style(lv_button_0, &style_pill_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_subject_add_observer_obj(inst->label, pill_button_lv_label_0_text_binding_cb, lv_label_0, inst);
        lv_obj_set_style_text_font(lv_label_0, font_micro, 0);
        lv_subject_add_observer_obj(subject_theme_dark, pill_button_lv_label_0_style_text_color_binding_cb, lv_label_0, inst);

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
    lv_free(inst->tone_snapshot);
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
    lv_obj_set_style_enabled(obj, pill_button_style_pill_jet_dark_ref, 0, lv_streq(inst->tone_snapshot, "jet") && lv_subject_get_int(subject_theme_dark) == 1);
}

static void pill_button_lv_button_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, pill_button_style_pill_ghost_dark_ref, 0, lv_streq(inst->tone_snapshot, "ghost") && lv_subject_get_int(subject_theme_dark) == 1);
}

static void pill_button_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(inst->label));
}

static void pill_button_lv_label_0_style_text_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pill_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_text_color(obj, lv_streq(inst->tone_snapshot, "ghost") ? lv_subject_get_int(subject_theme_dark) == 1 ? 0xF5F5F7 : 0x111113 : (lv_streq(inst->tone_snapshot, "jet") && lv_subject_get_int(subject_theme_dark) == 1 ? 0x09090B : 0xFFFFFF), 0);
}

