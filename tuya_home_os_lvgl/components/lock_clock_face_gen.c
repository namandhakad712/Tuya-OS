/**
 * @file lock_clock_face_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "lock_clock_face_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <variant>: the option index, so a binding can follow it */
    lv_subject_t * face;
} lock_clock_face_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t lock_clock_face_get_instance_event;
static void lock_clock_face_get_instance_cb(lv_event_t * e);
static lock_clock_face_t * lock_clock_face_get_instance(lv_obj_t * obj);
static void lock_clock_face_destroy_instance(lock_clock_face_t * inst);
static void lock_clock_face_delete_cb(lv_event_t * e);
static lv_style_t * lock_clock_face_style_clock_compact_ref; /* set in create(), read by a binding callback */
static void lock_clock_face_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_1_style_text_letter_space_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lock_clock_face_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_clock_compact;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_clock_compact);

        lv_style_set_text_font(&style_clock_compact, font_h3);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(lock_clock_face_get_instance_event == 0) lock_clock_face_get_instance_event = lv_event_register_id();
    lock_clock_face_t * inst = lv_malloc(sizeof(lock_clock_face_t));
    lv_memzero(inst, sizeof(lock_clock_face_t));
    inst->face = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->face, LOCK_CLOCK_FACE_FACE_EDITORIAL);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "lock_clock_face_#");
        lv_obj_add_event_cb(lv_obj_0, lock_clock_face_get_instance_cb, lock_clock_face_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_0, 8, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_date_str, lock_clock_face_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_text_font(lv_label_0, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_0, 2, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_time_str, lock_clock_face_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_text_font(lv_label_1, font_serif_64, 0);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_label_1_style_text_letter_space_binding_cb, lv_label_1, inst);
        lv_obj_add_style(lv_label_1, &style_clock_compact, 0);
        lock_clock_face_style_clock_compact_ref = &style_clock_compact;
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_label_1_style_enabled_cb, lv_label_1, inst);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_1, 8, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_2, 24);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(lv_obj_2, lv_color_hex(0x000000), 0);
        lv_obj_set_style_bg_opa(lv_obj_2, (255 * 55 / 100), 0);
        lv_obj_set_style_radius(lv_obj_2, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_2, 1, 0);
        lv_obj_set_style_border_color(lv_obj_2, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_border_opa(lv_obj_2, (255 * 25 / 100), 0);
        lv_obj_set_style_pad_left(lv_obj_2, 10, 0);
        lv_obj_set_style_pad_right(lv_obj_2, 10, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_2);
        lv_subject_add_observer_obj(subject_pomo_min, lock_clock_face_lv_label_2_text_binding_cb, lv_label_2, NULL);
        lv_obj_add_style(lv_label_2, &style_txt_white, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_3, 24);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_3, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(lv_obj_3, lv_color_hex(0x000000), 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 55 / 100), 0);
        lv_obj_set_style_radius(lv_obj_3, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_3, 1, 0);
        lv_obj_set_style_border_color(lv_obj_3, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_border_opa(lv_obj_3, (255 * 25 / 100), 0);
        lv_obj_set_style_pad_left(lv_obj_3, 10, 0);
        lv_obj_set_style_pad_right(lv_obj_3, 10, 0);
        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_3, "24C CLEAR");
        lv_obj_add_style(lv_label_3, &style_txt_white, 0);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, lock_clock_face_delete_cb, LV_EVENT_DELETE, inst);
    else lock_clock_face_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void lock_clock_face_set_face(lv_obj_t * obj, lock_clock_face_face_t face)
{
    lock_clock_face_t * inst = lock_clock_face_get_instance(obj);
    if(inst) lv_subject_set_int(inst->face, face);
}

lock_clock_face_face_t lock_clock_face_get_face(lv_obj_t * obj)
{
    lock_clock_face_t * inst = lock_clock_face_get_instance(obj);
    return inst ? (lock_clock_face_face_t)lv_subject_get_int(inst->face) : (lock_clock_face_face_t)0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lock_clock_face_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static lock_clock_face_t * lock_clock_face_get_instance(lv_obj_t * obj)
{
    lock_clock_face_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, lock_clock_face_get_instance_event, &inst);
    }
    return inst;
}

static void lock_clock_face_destroy_instance(lock_clock_face_t * inst)
{
    lv_subject_delete(inst->face);
    lv_free(inst);
}

static void lock_clock_face_delete_cb(lv_event_t * e)
{
    lock_clock_face_destroy_instance(lv_event_get_user_data(e));
}

static void lock_clock_face_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

static void lock_clock_face_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void lock_clock_face_lv_label_1_style_text_letter_space_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_text_letter_space(obj, lv_subject_get_int(inst->face) == LOCK_CLOCK_FACE_FACE_MONO ? 4 : 0, 0);
}

static void lock_clock_face_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, lock_clock_face_style_clock_compact_ref, 0, lv_subject_get_int(inst->face) == LOCK_CLOCK_FACE_FACE_COMPACT);
}

static void lock_clock_face_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%d%s", "FOCUS ", (int)(lv_subject_get_int(subject_pomo_min)), ":00");
    lv_label_set_text(obj, eval_buf_1);
}

