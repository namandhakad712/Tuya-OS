/**
 * @file pcb_led_node_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "pcb_led_node_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * on;

    /* A plain <prop> a binding froze. The runtime inlines it, because it
     * re-parses the view per instance; the generator compiles once, so the value
     * is kept here and read back in the callback. A plain field, not a subject:
     * nothing ever notifies on it. */
    lv_color_t led_color_snapshot;
} pcb_led_node_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t pcb_led_node_get_instance_event;
static void pcb_led_node_get_instance_cb(lv_event_t * e);
static pcb_led_node_t * pcb_led_node_get_instance(lv_obj_t * obj);
static void pcb_led_node_destroy_instance(pcb_led_node_t * inst);
static void pcb_led_node_delete_cb(lv_event_t * e);
static void pcb_led_node_lv_button_0_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pcb_led_node_lv_obj_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pcb_led_node_lv_led_0_brightness_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * pcb_led_node_create(lv_obj_t * parent, const char * pin_name, lv_color_t led_color, int32_t on)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(pcb_led_node_get_instance_event == 0) pcb_led_node_get_instance_event = lv_event_register_id();
    pcb_led_node_t * inst = lv_malloc(sizeof(pcb_led_node_t));
    lv_memzero(inst, sizeof(pcb_led_node_t));
    inst->on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->on, on);
    inst->led_color_snapshot = led_color;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "pcb_led_node_#");
        lv_obj_add_event_cb(lv_button_0, pcb_led_node_get_instance_cb, pcb_led_node_get_instance_event, inst);
        lv_obj_set_width(lv_button_0, 138);
        lv_obj_set_height(lv_button_0, 50);
        lv_obj_set_flex_flow(lv_button_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_button_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(lv_button_0, COL_PCB_MASK, 0);
        lv_obj_set_style_bg_opa(lv_button_0, (255 * 100 / 100), 0);
        lv_subject_add_observer_obj(inst->on, pcb_led_node_lv_button_0_style_border_color_binding_cb, lv_button_0, inst);
        lv_obj_set_style_border_width(lv_button_0, 1, 0);
        lv_obj_set_style_radius(lv_button_0, RADIUS_MD, 0);
        lv_obj_set_style_pad_left(lv_button_0, 10, 0);
        lv_obj_set_style_pad_right(lv_button_0, 10, 0);

        lv_obj_add_style(lv_button_0, &style_pill_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_obj_0 = lv_obj_create(lv_button_0);
        lv_obj_set_width(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 2, 0);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, pin_name);
        lv_obj_add_style(lv_label_0, &style_txt_pcb, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 36);
        lv_obj_set_height(lv_obj_1, 3);
        lv_obj_set_style_radius(lv_obj_1, 2, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_subject_add_observer_obj(inst->on, pcb_led_node_lv_obj_1_style_bg_color_binding_cb, lv_obj_1, inst);

        lv_obj_t * lv_led_0 = lv_led_create(lv_button_0);
        lv_obj_set_width(lv_led_0, 18);
        lv_obj_set_height(lv_led_0, 18);
        lv_led_set_color(lv_led_0, led_color);
        lv_subject_add_observer_obj(inst->on, pcb_led_node_lv_led_0_brightness_binding_cb, lv_led_0, inst);
        lv_obj_set_clickable(lv_led_0, false);

        the_root = lv_button_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, pcb_led_node_delete_cb, LV_EVENT_DELETE, inst);
    else pcb_led_node_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void pcb_led_node_set_on(lv_obj_t * obj, int32_t on)
{
    pcb_led_node_t * inst = pcb_led_node_get_instance(obj);
    if(inst) lv_subject_set_int(inst->on, on);
}

int32_t pcb_led_node_get_on(lv_obj_t * obj)
{
    pcb_led_node_t * inst = pcb_led_node_get_instance(obj);
    return inst ? (int32_t)lv_subject_get_int(inst->on) : (int32_t)0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void pcb_led_node_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static pcb_led_node_t * pcb_led_node_get_instance(lv_obj_t * obj)
{
    pcb_led_node_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, pcb_led_node_get_instance_event, &inst);
    }
    return inst;
}

static void pcb_led_node_destroy_instance(pcb_led_node_t * inst)
{
    lv_subject_delete(inst->on);
    lv_free(inst);
}

static void pcb_led_node_delete_cb(lv_event_t * e)
{
    pcb_led_node_destroy_instance(lv_event_get_user_data(e));
}

static void pcb_led_node_lv_button_0_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pcb_led_node_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_border_color(obj, lv_subject_get_int(inst->on) == 1 ? inst->led_color_snapshot : lv_color_hex(0x1F3D30), 0);
}

static void pcb_led_node_lv_obj_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pcb_led_node_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(inst->on) == 1 ? inst->led_color_snapshot : lv_color_hex(0x1F4D3A), 0);
}

static void pcb_led_node_lv_led_0_brightness_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    pcb_led_node_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_led_set_brightness(obj, lv_subject_get_int(inst->on) == 1 ? 255 : 25);
}

