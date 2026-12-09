/**
 * @file face_metal_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "face_metal_gen.h"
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
} face_metal_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_anim_timeline_t * timeline_timeline_spin_create(lv_obj_t * obj);

static uint32_t face_metal_get_instance_event;
static void face_metal_get_instance_cb(lv_event_t * e);
static face_metal_t * face_metal_get_instance(lv_obj_t * obj);
static void face_metal_destroy_instance(face_metal_t * inst);
static void face_metal_delete_cb(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * face_metal_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_metal_track;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_metal_track);

        lv_style_set_line_width(&style_metal_track, 1);
        lv_style_set_line_color(&style_metal_track, COL_GREY_600);
        lv_style_set_line_opa(&style_metal_track, (255 * 85 / 100));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(face_metal_get_instance_event == 0) face_metal_get_instance_event = lv_event_register_id();
    face_metal_t * inst = lv_malloc(sizeof(face_metal_t));
    lv_memzero(inst, sizeof(face_metal_t));

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "face_metal_#");
        lv_obj_add_event_cb(lv_obj_0, face_metal_get_instance_cb, face_metal_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 216);
        lv_obj_set_style_radius(lv_obj_0, RADIUS_CARD, 0);
        lv_obj_set_style_clip_corner(lv_obj_0, true, 0);
        lv_obj_set_style_border_width(lv_obj_0, 1, 0);
        lv_obj_set_style_border_color(lv_obj_0, COL_BORDER_LIGHT, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 10, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_subtle, 0);
        lv_obj_t * disc = lv_obj_create(lv_obj_0);
        lv_obj_set_name(disc, "disc");
        lv_obj_set_width(disc, 168);
        lv_obj_set_height(disc, 168);
        lv_obj_set_align(disc, LV_ALIGN_CENTER);
        lv_obj_set_style_radius(disc, RADIUS_PILL, 0);
        lv_obj_set_style_bg_grad_dir(disc, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_color(disc, COL_PAPER, 0);
        lv_obj_set_style_bg_grad_color(disc, COL_GREY_400, 0);
        lv_obj_set_style_border_width(disc, 1, 0);
        lv_obj_set_style_border_color(disc, COL_GREY_300, 0);
        lv_obj_set_style_shadow_width(disc, 20, 0);
        lv_obj_set_style_shadow_opa(disc, (255 * 28 / 100), 0);
        lv_obj_set_style_shadow_offset_y(disc, 8, 0);
        lv_obj_set_scrollable(disc, false);
        lv_obj_t * lv_scale_0 = lv_scale_create(disc);
        lv_obj_set_width(lv_scale_0, 150);
        lv_obj_set_height(lv_scale_0, 150);
        lv_obj_set_align(lv_scale_0, LV_ALIGN_CENTER);
        lv_scale_set_mode(lv_scale_0, LV_SCALE_MODE_ROUND_INNER);
        lv_scale_set_total_tick_count(lv_scale_0, 60);
        lv_scale_set_major_tick_every(lv_scale_0, 5);
        lv_scale_set_label_show(lv_scale_0, false);
        lv_scale_set_angle_range(lv_scale_0, 270);
        lv_scale_set_rotation(lv_scale_0, 135);
        lv_obj_add_style(lv_scale_0, &style_metal_track, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(disc);
        lv_obj_set_width(lv_obj_1, 8);
        lv_obj_set_height(lv_obj_1, 8);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_1, 10);
        lv_obj_set_style_radius(lv_obj_1, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_1, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_1, (255 * 100 / 100), 0);

        lv_obj_t * lv_label_0 = lv_label_create(disc);
        lv_label_set_text(lv_label_0, "68%");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0x111113), 0);
        lv_obj_set_style_text_font(lv_label_0, font_serif_32, 0);

        lv_obj_t * lv_label_1 = lv_label_create(disc);
        lv_label_set_text(lv_label_1, "PWM");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_1, 24);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0x5C5C66), 0);
        lv_obj_set_style_text_font(lv_label_1, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_1, 2, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, "BRAUN • CONICAL");
        lv_obj_set_align(lv_label_2, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_style_text_color(lv_label_2, COL_MUTED_LIGHT, 0);
        lv_obj_set_style_text_font(lv_label_2, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_2, 2, 0);


        /* create animation timeline(s) */
        lv_anim_timeline_t ** at_array = lv_malloc(sizeof(lv_anim_timeline_t *) * _FACE_METAL_TIMELINE_CNT);
        at_array[FACE_METAL_TIMELINE_TIMELINE_SPIN] = timeline_timeline_spin_create(lv_obj_0);
        inst->timelines = at_array;

        lv_obj_add_play_timeline_event(lv_obj_0, LV_EVENT_CLICKED, face_metal_get_timeline(lv_obj_0, FACE_METAL_TIMELINE_TIMELINE_SPIN), 0, false);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, face_metal_delete_cb, LV_EVENT_DELETE, inst);
    else face_metal_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

lv_anim_timeline_t * face_metal_get_timeline(lv_obj_t * obj, face_metal_timeline_t timeline_id)
{
    if ((uint32_t)timeline_id >= _FACE_METAL_TIMELINE_CNT) {
        LV_LOG_WARN("face_metal has no timeline with %d ID", timeline_id);
        return NULL;
    }

    face_metal_t * inst = face_metal_get_instance(obj);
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

static lv_anim_timeline_t * timeline_timeline_spin_create(lv_obj_t * obj)
{
    lv_anim_timeline_t * at = lv_anim_timeline_create();
    lv_anim_timeline_t * at_to_merge = NULL;

    lv_anim_t a;
    uint32_t selector_and_prop;

    selector_and_prop = ((LV_STYLE_TRANSFORM_ROTATION & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "disc"));
    lv_anim_set_values(&a, 0, 450);
    lv_anim_set_duration(&a, 700);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_timeline_add(at, 0, &a);

    return at;
}

static void face_metal_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static face_metal_t * face_metal_get_instance(lv_obj_t * obj)
{
    face_metal_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, face_metal_get_instance_event, &inst);
    }
    return inst;
}

static void face_metal_destroy_instance(face_metal_t * inst)
{
    if(inst->timelines) {
        for(uint32_t i = 0; i < 1; i++) lv_anim_timeline_delete(inst->timelines[i]);
        lv_free(inst->timelines);
    }
    lv_free(inst);
}

static void face_metal_delete_cb(lv_event_t * e)
{
    face_metal_destroy_instance(lv_event_get_user_data(e));
}

