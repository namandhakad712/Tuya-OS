/**
 * @file radar_sweep_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "radar_sweep_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* Index is the <COMP>_TIMELINE_* enum. Kept here rather than the root's
     * user_data, which stays free for the user. */
    lv_anim_timeline_t ** timelines;
} radar_sweep_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_anim_timeline_t * timeline_timeline_sweep_create(lv_obj_t * obj);

static uint32_t radar_sweep_get_instance_event;
static void radar_sweep_get_instance_cb(lv_event_t * e);
static radar_sweep_t * radar_sweep_get_instance(lv_obj_t * obj);
static void radar_sweep_destroy_instance(radar_sweep_t * inst);
static void radar_sweep_delete_cb(lv_event_t * e);
/* Private event code for a condition trigger. One per XML element, never per
 * instance, so it cannot run away. */
static lv_event_code_t radar_sweep_play_timeline_event_trigger_code;

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * radar_sweep_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(radar_sweep_get_instance_event == 0) radar_sweep_get_instance_event = lv_event_register_id();
    radar_sweep_t * inst = lv_malloc(sizeof(radar_sweep_t));
    lv_memzero(inst, sizeof(radar_sweep_t));

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "radar_sweep_#");
        lv_obj_add_event_cb(lv_obj_0, radar_sweep_get_instance_cb, radar_sweep_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, 2);
        lv_obj_set_height(lv_obj_0, 110);
        lv_obj_set_style_bg_grad_dir(lv_obj_0, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_color(lv_obj_0, COL_COBALT, 0);
        lv_obj_set_style_bg_grad_color(lv_obj_0, COL_BG_LIGHT, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 80 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_transform_pivot_y(lv_obj_0, lv_pct(100), 0);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_scrollable(lv_obj_0, false);

        if(radar_sweep_play_timeline_event_trigger_code == 0) radar_sweep_play_timeline_event_trigger_code = lv_event_register_id();

        /* create animation timeline(s) */
        lv_anim_timeline_t ** at_array = lv_malloc(sizeof(lv_anim_timeline_t *) * _RADAR_SWEEP_TIMELINE_CNT);
        at_array[RADAR_SWEEP_TIMELINE_TIMELINE_SWEEP] = timeline_timeline_sweep_create(lv_obj_0);
        inst->timelines = at_array;

        lv_obj_add_play_timeline_event(lv_obj_0, radar_sweep_play_timeline_event_trigger_code, radar_sweep_get_timeline(lv_obj_0, RADAR_SWEEP_TIMELINE_TIMELINE_SWEEP), 0, false);
        if(true) lv_obj_send_event(lv_obj_0, radar_sweep_play_timeline_event_trigger_code, NULL);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, radar_sweep_delete_cb, LV_EVENT_DELETE, inst);
    else radar_sweep_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

lv_anim_timeline_t * radar_sweep_get_timeline(lv_obj_t * obj, radar_sweep_timeline_t timeline_id)
{
    if ((uint32_t)timeline_id >= _RADAR_SWEEP_TIMELINE_CNT) {
        LV_LOG_WARN("radar_sweep has no timeline with %d ID", timeline_id);
        return NULL;
    }

    radar_sweep_t * inst = radar_sweep_get_instance(obj);
    return inst ? inst->timelines[timeline_id] : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/* Helper function to execute animations */
static void int_anim_exec_cb(lv_anim_t * a, int32_t v)
{
    uint32_t data = (lv_uintptr_t)lv_anim_get_user_data(a);
    lv_style_prop_t prop = data >> 24;
    lv_style_selector_t selector = data & 0x00ffffff;

    lv_style_value_t style_value;
    style_value.num = v;
    lv_obj_set_local_style_prop(a->var, prop, style_value, selector);
}

static lv_anim_timeline_t * timeline_timeline_sweep_create(lv_obj_t * obj)
{
    lv_anim_timeline_t * at = lv_anim_timeline_create();
    lv_anim_timeline_set_repeat_count(at, LV_ANIM_REPEAT_INFINITE);
    lv_anim_timeline_t * at_to_merge = NULL;

    lv_anim_t a;
    uint32_t selector_and_prop;

    selector_and_prop = ((LV_STYLE_TRANSFORM_ROTATION & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, obj);
    lv_anim_set_values(&a, 0, 3600);
    lv_anim_set_duration(&a, 2600);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 0, &a);

    return at;
}

static void radar_sweep_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static radar_sweep_t * radar_sweep_get_instance(lv_obj_t * obj)
{
    radar_sweep_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, radar_sweep_get_instance_event, &inst);
    }
    return inst;
}

static void radar_sweep_destroy_instance(radar_sweep_t * inst)
{
    if(inst->timelines) {
        for(uint32_t i = 0; i < 1; i++) lv_anim_timeline_delete(inst->timelines[i]);
        lv_free(inst->timelines);
    }
    lv_free(inst);
}

static void radar_sweep_delete_cb(lv_event_t * e)
{
    radar_sweep_destroy_instance(lv_event_get_user_data(e));
}

