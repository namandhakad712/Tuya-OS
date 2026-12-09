/**
 * @file rf_radar_blip_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "rf_radar_blip_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <variant>: the option index, so a binding can follow it */
    lv_subject_t * radio;

    /* A plain <prop> a binding froze. The runtime inlines it, because it
     * re-parses the view per instance; the generator compiles once, so the value
     * is kept here and read back in the callback. A plain field, not a subject:
     * nothing ever notifies on it. */
    char * dev_name_snapshot;
    char * dev_rssi_snapshot;
    char * dev_mac_snapshot;
} rf_radar_blip_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t rf_radar_blip_get_instance_event;
static void rf_radar_blip_get_instance_cb(lv_event_t * e);
static rf_radar_blip_t * rf_radar_blip_get_instance(lv_obj_t * obj);
static void rf_radar_blip_destroy_instance(rf_radar_blip_t * inst);
static void rf_radar_blip_delete_cb(lv_event_t * e);
static void rf_radar_blip_lv_button_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void rf_radar_blip_set_subject_cb(lv_event_t * e);
static void rf_radar_blip_set_subject_cb_2(lv_event_t * e);
static void rf_radar_blip_set_subject_cb_3(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * rf_radar_blip_create(lv_obj_t * parent, const char * dev_name, const char * dev_rssi, const char * dev_mac)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(rf_radar_blip_get_instance_event == 0) rf_radar_blip_get_instance_event = lv_event_register_id();
    rf_radar_blip_t * inst = lv_malloc(sizeof(rf_radar_blip_t));
    lv_memzero(inst, sizeof(rf_radar_blip_t));
    inst->radio = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->radio, RF_RADAR_BLIP_RADIO_BLE);
    inst->dev_name_snapshot = lv_strdup(dev_name);
    inst->dev_rssi_snapshot = lv_strdup(dev_rssi);
    inst->dev_mac_snapshot = lv_strdup(dev_mac);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "rf_radar_blip_#");
        lv_obj_add_event_cb(lv_button_0, rf_radar_blip_get_instance_cb, rf_radar_blip_get_instance_event, inst);
        lv_obj_set_width(lv_button_0, 18);
        lv_obj_set_height(lv_button_0, 18);
        lv_obj_set_style_radius(lv_button_0, 5, 0);
        lv_subject_add_observer_obj(inst->radio, rf_radar_blip_lv_button_0_style_bg_color_binding_cb, lv_button_0, inst);
        lv_obj_set_style_bg_opa(lv_button_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_button_0, 2, 0);
        lv_obj_set_style_border_color(lv_button_0, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_pad_all(lv_button_0, 0, 0);

        lv_obj_add_style(lv_button_0, &style_pill_pressed, LV_STATE_PRESSED);
        lv_obj_add_event_cb(lv_button_0, rf_radar_blip_set_subject_cb, LV_EVENT_CLICKED, inst);
        lv_obj_add_event_cb(lv_button_0, rf_radar_blip_set_subject_cb_2, LV_EVENT_CLICKED, inst);
        lv_obj_add_event_cb(lv_button_0, rf_radar_blip_set_subject_cb_3, LV_EVENT_CLICKED, inst);

        the_root = lv_button_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, rf_radar_blip_delete_cb, LV_EVENT_DELETE, inst);
    else rf_radar_blip_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void rf_radar_blip_set_radio(lv_obj_t * obj, rf_radar_blip_radio_t radio)
{
    rf_radar_blip_t * inst = rf_radar_blip_get_instance(obj);
    if(inst) lv_subject_set_int(inst->radio, radio);
}

rf_radar_blip_radio_t rf_radar_blip_get_radio(lv_obj_t * obj)
{
    rf_radar_blip_t * inst = rf_radar_blip_get_instance(obj);
    return inst ? (rf_radar_blip_radio_t)lv_subject_get_int(inst->radio) : (rf_radar_blip_radio_t)0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void rf_radar_blip_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static rf_radar_blip_t * rf_radar_blip_get_instance(lv_obj_t * obj)
{
    rf_radar_blip_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, rf_radar_blip_get_instance_event, &inst);
    }
    return inst;
}

static void rf_radar_blip_destroy_instance(rf_radar_blip_t * inst)
{
    lv_subject_delete(inst->radio);
    lv_free(inst->dev_name_snapshot);
    lv_free(inst->dev_rssi_snapshot);
    lv_free(inst->dev_mac_snapshot);
    lv_free(inst);
}

static void rf_radar_blip_delete_cb(lv_event_t * e)
{
    rf_radar_blip_destroy_instance(lv_event_get_user_data(e));
}

static void rf_radar_blip_lv_button_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    rf_radar_blip_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(inst->radio) == RF_RADAR_BLIP_RADIO_WIFI ? lv_color_hex(0xFF6B35) : lv_color_hex(0x294BFF), 0);
}

static void rf_radar_blip_set_subject_cb(lv_event_t * e)
{
    rf_radar_blip_t * inst = lv_event_get_user_data(e);
    lv_subject_set_string(subject_rf_name, inst->dev_name_snapshot);
}

static void rf_radar_blip_set_subject_cb_2(lv_event_t * e)
{
    rf_radar_blip_t * inst = lv_event_get_user_data(e);
    lv_subject_set_string(subject_rf_rssi, inst->dev_rssi_snapshot);
}

static void rf_radar_blip_set_subject_cb_3(lv_event_t * e)
{
    rf_radar_blip_t * inst = lv_event_get_user_data(e);
    lv_subject_set_string(subject_rf_mac, inst->dev_mac_snapshot);
}

