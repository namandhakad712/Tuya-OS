/**
 * @file tuya_home_os_gen.h
 */

#ifndef LVGL_PRO_TUYA_HOME_OS_GEN_H
#define LVGL_PRO_TUYA_HOME_OS_GEN_H

#ifndef UI_SUBJECT_STRING_LENGTH
#define UI_SUBJECT_STRING_LENGTH 256
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif



/* Prototypes for target functions, needed by responsive const definitions */

void tuya_home_os_set_target(uint32_t target);
uint32_t tuya_home_os_get_target(void);
bool tuya_home_os_check_target(uint32_t target);

/*********************
 *      DEFINES
 *********************/

#define TUYA_HOME_OS_TARGET_UNDEFINED  (0 << 1)
#define TUYA_HOME_OS_TARGET_TARGET1    (1 << 1)
#define TUYA_HOME_OS_TARGET_ALL        0x0FFFFFFF

/* By default compile for all targets, allowing to switch to any targets at runtime */
#ifndef TUYA_HOME_OS_COMPILE_TARGET
#define TUYA_HOME_OS_COMPILE_TARGET TUYA_HOME_OS_TARGET_ALL
#endif

#define TUYA_HOME_OS_CHECK_COMPILE_TARGET(target) (TUYA_HOME_OS_COMPILE_TARGET & (target) ? 1 : 0)

#define SPACE_XS (4)
#define SPACE_SM (8)
#define SPACE_MD (12)
#define SPACE_LG (16)
#define RADIUS_SM (8)
#define RADIUS_MD (12)
#define RADIUS_CARD (16)
#define RADIUS_PILL (999)
#define HAIRLINE (1)
#define OPA_MUTED ((255 * 60 / 100))
#define COL_BG_LIGHT (lv_color_hex(0xF7F7F4))
#define COL_SURFACE_LIGHT (lv_color_hex(0xFFFFFF))
#define COL_SUBTLE_LIGHT (lv_color_hex(0xF1F1EC))
#define COL_BORDER_LIGHT (lv_color_hex(0xE5E5DF))
#define COL_INK_LIGHT (lv_color_hex(0x111113))
#define COL_SUB_LIGHT (lv_color_hex(0x5C5C66))
#define COL_MUTED_LIGHT (lv_color_hex(0x91919C))
#define COL_BG_DARK (lv_color_hex(0x050507))
#define COL_SURFACE_DARK (lv_color_hex(0x0E0E12))
#define COL_SUBTLE_DARK (lv_color_hex(0x16161D))
#define COL_BORDER_DARK (lv_color_hex(0x23232C))
#define COL_INK_DARK (lv_color_hex(0xF5F5F7))
#define COL_SUB_DARK (lv_color_hex(0x9898A6))
#define COL_MUTED_DARK (lv_color_hex(0x5C5C68))
#define COL_COBALT (lv_color_hex(0x294BFF))
#define COL_COBALT_DARK (lv_color_hex(0x6E82FF))
#define COL_PERIWINKLE (lv_color_hex(0x9EA4FF))
#define COL_PERIWINKLE_DARK (lv_color_hex(0xC084FC))
#define COL_CORAL (lv_color_hex(0xFF6B35))
#define COL_CORAL_DARK (lv_color_hex(0xFF7B47))
#define COL_EMERALD (lv_color_hex(0x10B981))
#define COL_EMERALD_DARK (lv_color_hex(0x22C55E))
#define COL_OCHRE (lv_color_hex(0xB47B2B))
#define COL_OCHRE_DARK (lv_color_hex(0xEAB308))
#define COL_PCB_MASK (lv_color_hex(0x0C1A14))
#define COL_PCB_BORDER (lv_color_hex(0x1F3D30))
#define COL_PCB_SILK (lv_color_hex(0x6EE7B7))
#define COL_ISLAND_BG (lv_color_hex(0x0A0A0D))
#define COL_WHITE (lv_color_hex(0xFFFFFF))
#define COL_BLACK (lv_color_hex(0x000000))
#define COL_AMBER (lv_color_hex(0xFBBF24))
#define COL_VIOLET (lv_color_hex(0xA855F7))
#define COL_NIGHT (lv_color_hex(0x0A0B12))
#define COL_MIDNIGHT (lv_color_hex(0x070913))
#define COL_ORBIT (lv_color_hex(0x2E3A78))
#define COL_SUNSET (lv_color_hex(0xF97316))
#define COL_ROYAL (lv_color_hex(0x1D4ED8))
#define COL_PEACH (lv_color_hex(0xFFC9B0))
#define COL_CREAM (lv_color_hex(0xFFF3D6))
#define COL_SOFT (lv_color_hex(0xD8C7FF))
#define COL_AURORA (lv_color_hex(0x6E82FF))
#define COL_GREY_300 (lv_color_hex(0xB9BAC4))
#define COL_GREY_400 (lv_color_hex(0x9CA3AF))
#define COL_GREY_600 (lv_color_hex(0x6B7280))
#define COL_PAPER (lv_color_hex(0xF8F8FA))
#define COL_DIAL_BG (lv_color_hex(0x0A0A0D))
#define COL_STEEL (lv_color_hex(0x5C5C68))
#define COL_GREY_500 (lv_color_hex(0x9898A6))


#ifndef LV_XML_EVAL_STRING_BUF_SIZE
    #define LV_XML_EVAL_STRING_BUF_SIZE 256
#endif

/**
 * Animation path of a style transition with a `bezier(…)` easing. The control
 * points come from the transition descriptor's `user_data`, as a transition
 * descriptor cannot store animation parameters itself.
 */
static inline int32_t tuya_home_os_style_transition_bezier_path_helper(const lv_anim_t * a)
{
    const lv_anim_bezier3_para_t * para = (const lv_anim_bezier3_para_t *)lv_anim_get_user_data(a);
    if(para == NULL) return lv_anim_path_linear(a);

    lv_anim_t a_tmp = *a;
    lv_anim_set_bezier3_param(&a_tmp, para->x1, para->y1, para->x2, para->y2);
    return lv_anim_path_custom_bezier3(&a_tmp);
}

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/*-------------------
 * Permanent screens
 *------------------*/

extern lv_obj_t * screen_ai_rabbit;
extern lv_obj_t * screen_browser;
extern lv_obj_t * screen_calc;
extern lv_obj_t * screen_calendar;
extern lv_obj_t * screen_climate;
extern lv_obj_t * screen_confirm;
extern lv_obj_t * screen_dimmer;
extern lv_obj_t * screen_energy;
extern lv_obj_t * screen_home;
extern lv_obj_t * screen_home_2;
extern lv_obj_t * screen_lock;
extern lv_obj_t * screen_news;
extern lv_obj_t * screen_notes;
extern lv_obj_t * screen_paint;
extern lv_obj_t * screen_pcb_led;
extern lv_obj_t * screen_quick;
extern lv_obj_t * screen_radar;
extern lv_obj_t * screen_settings;
extern lv_obj_t * screen_stand;
extern lv_obj_t * screen_timer;

/*----------------
 * Global styles
 *----------------*/

extern lv_style_t style_scr;
extern lv_style_t style_scr_dark;
extern lv_style_t style_card;
extern lv_style_t style_card_dark;
extern lv_style_t style_card_pressed;
extern lv_style_t style_subtle;
extern lv_style_t style_subtle_dark;
extern lv_style_t style_pcb_board;
extern lv_style_t style_pill_jet;
extern lv_style_t style_pill_jet_dark;
extern lv_style_t style_pill_cobalt;
extern lv_style_t style_pill_coral;
extern lv_style_t style_pill_ghost;
extern lv_style_t style_pill_ghost_dark;
extern lv_style_t style_pill_pressed;
extern lv_style_t style_txt_hero;
extern lv_style_t style_txt_hero_dark;
extern lv_style_t style_txt_stat;
extern lv_style_t style_txt_stat_dark;
extern lv_style_t style_txt_h3;
extern lv_style_t style_txt_h3_dark;
extern lv_style_t style_txt_body;
extern lv_style_t style_txt_body_dark;
extern lv_style_t style_txt_body_md;
extern lv_style_t style_txt_body_md_dark;
extern lv_style_t style_txt_dark;
extern lv_style_t style_txt_h2;
extern lv_style_t style_txt_sub;
extern lv_style_t style_txt_sub_dark;
extern lv_style_t style_txt_muted;
extern lv_style_t style_txt_muted_dark;
extern lv_style_t style_txt_cobalt;
extern lv_style_t style_txt_cobalt_dark;
extern lv_style_t style_txt_coral;
extern lv_style_t style_txt_emerald;
extern lv_style_t style_txt_ochre;
extern lv_style_t style_txt_white;
extern lv_style_t style_txt_white_hero;
extern lv_style_t style_txt_white_body;
extern lv_style_t style_txt_pcb;
extern lv_style_t style_clean;
extern lv_style_t style_switch_track;
extern lv_style_t style_switch_track_on;
extern lv_style_t style_switch_knob;
extern lv_style_t style_txt_clock_96;
extern lv_style_t style_txt_clock_colon;
extern lv_style_t style_glass;
extern lv_style_t style_glass_dark;
extern lv_style_t style_float;
extern lv_style_t style_press;
extern lv_style_t style_txt_display;
extern lv_style_t style_txt_h1;
extern lv_style_t style_txt_caption;
extern lv_style_t style_txt_caption_dark;
extern lv_style_t style_face_card;
extern lv_style_t style_face_caption;
extern lv_style_t style_face_scrim;
extern lv_style_t style_cal_text;
extern lv_style_t style_cal_text_dark;

/*----------------
 * Fonts
 *----------------*/

/* Targets: any */
extern lv_font_t * font_serif_96;
extern lv_font_t * font_serif_64;
extern lv_font_t * font_serif_32;
extern lv_font_t * font_body_14;
extern lv_font_t * font_body_16;
extern lv_font_t * font_h3;
extern lv_font_t * font_micro;


/*----------------
 * Images
 *----------------*/

/* Targets: any */
extern const void * icon_back;
extern const void * icon_timer;
extern const void * icon_calendar;
extern const void * icon_radar;
extern const void * icon_cpu;
extern const void * icon_globe;
extern const void * icon_brush;
extern const void * icon_file_text;
extern const void * icon_calculator;
extern const void * icon_newspaper;
extern const void * icon_lamp;
extern const void * icon_thermometer;
extern const void * icon_zap;
extern const void * icon_lock;
extern const void * icon_settings;
extern const void * icon_mic;
extern const void * icon_sun;
extern const void * photo_1;
extern const void * photo_2;
extern const void * photo_3;

/*----------------
 * Subjects
 *----------------*/

extern lv_subject_t * subject_theme_dark;
extern lv_subject_t * subject_accent_idx;
extern lv_subject_t * subject_backlight;
extern lv_subject_t * subject_volume;
extern lv_subject_t * subject_wifi_on;
extern lv_subject_t * subject_ble_on;
extern lv_subject_t * subject_reduce_motion;
extern lv_subject_t * subject_large_text;
extern lv_subject_t * subject_notes_dictating;
extern lv_subject_t * subject_haptics_on;
extern lv_subject_t * subject_lock_wp;
extern lv_subject_t * subject_lock_clock_style;
extern lv_subject_t * subject_pomo_min;
extern lv_subject_t * subject_pomo_running;
extern lv_subject_t * subject_countdown_min;
extern lv_subject_t * subject_led_io4;
extern lv_subject_t * subject_led_io7;
extern lv_subject_t * subject_led_io12;
extern lv_subject_t * subject_led_rgb;
extern lv_subject_t * subject_led_pwm;
extern lv_subject_t * subject_led_on;
extern lv_subject_t * subject_led_level;
extern lv_subject_t * subject_led_mode;
extern lv_subject_t * subject_rf_filter;
extern lv_subject_t * subject_rf_name;
extern lv_subject_t * subject_rf_rssi;
extern lv_subject_t * subject_rf_mac;
extern lv_subject_t * subject_living_on;
extern lv_subject_t * subject_living_pct;
extern lv_subject_t * subject_living_kelvin;
extern lv_subject_t * subject_climate_temp10;
extern lv_subject_t * subject_ai_skin;
extern lv_subject_t * subject_ai_talking;
extern lv_subject_t * subject_ai_reply;
extern lv_subject_t * subject_calc_expr;
extern lv_subject_t * subject_calc_display;
extern lv_subject_t * subject_browser_state;
extern lv_subject_t * subject_stand_mode;
extern lv_subject_t * subject_muted;
extern lv_subject_t * subject_time_24h;
extern lv_subject_t * subject_hh;
extern lv_subject_t * subject_mm;
extern lv_subject_t * subject_ampm;
extern lv_subject_t * subject_time_str;
extern lv_subject_t * subject_news_1;
extern lv_subject_t * subject_news_2;
extern lv_subject_t * subject_news_3;
extern lv_subject_t * subject_news_body;
extern lv_subject_t * subject_energy_w;
extern lv_subject_t * subject_energy_kwh10;
extern lv_subject_t * subject_quote;
extern lv_subject_t * subject_quote_author;
extern lv_subject_t * subject_lock_photo_idx;
extern lv_subject_t * subject_timer_remain;
extern lv_subject_t * subject_timer_total;
extern lv_subject_t * subject_timer_custom_open;
extern lv_subject_t * subject_timer_h;
extern lv_subject_t * subject_timer_m;
extern lv_subject_t * subject_timer_s;
extern lv_subject_t * subject_timer_label;
extern lv_subject_t * subject_date_str;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/*----------------
 * Event Callbacks
 *----------------*/

/*----------------
 * Easing Callbacks
 *----------------*/

/**
 * Initialize the component library
 */

void tuya_home_os_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widgets, components and screens of this library*/
#include "components/agenda_row_gen.h"
#include "components/ai_orb_stage_gen.h"
#include "components/app_rail_gen.h"
#include "components/app_squircle_gen.h"
#include "components/bayer_wallpaper_gen.h"
#include "components/calc_key_gen.h"
#include "components/editorial_stat_card_gen.h"
#include "components/emerald_switch_gen.h"
#include "components/empty_state_gen.h"
#include "components/face_flip_gen.h"
#include "components/face_metal_gen.h"
#include "components/face_orrery_gen.h"
#include "components/face_rabbit_gen.h"
#include "components/face_solar_gen.h"
#include "components/face_thermal_gen.h"
#include "components/led_orb_gen.h"
#include "components/lock_clock_face_gen.h"
#include "components/matrix_equalizer_gen.h"
#include "components/pill_button_gen.h"
#include "components/pomo_dial_arc_gen.h"
#include "components/radar_sweep_gen.h"
#include "components/setting_slider_row_gen.h"
#include "components/split_curtain_dimmer_gen.h"
#include "components/status_island_gen.h"
#include "components/top_bar_gen.h"
#include "components/watch_dial_gen.h"
#include "screens/screen_ai_rabbit_gen.h"
#include "screens/screen_browser_gen.h"
#include "screens/screen_calc_gen.h"
#include "screens/screen_calendar_gen.h"
#include "screens/screen_climate_gen.h"
#include "screens/screen_confirm_gen.h"
#include "screens/screen_dimmer_gen.h"
#include "screens/screen_energy_gen.h"
#include "screens/screen_home_2_gen.h"
#include "screens/screen_home_gen.h"
#include "screens/screen_lock_gen.h"
#include "screens/screen_news_gen.h"
#include "screens/screen_notes_gen.h"
#include "screens/screen_paint_gen.h"
#include "screens/screen_pcb_led_gen.h"
#include "screens/screen_quick_gen.h"
#include "screens/screen_radar_gen.h"
#include "screens/screen_settings_gen.h"
#include "screens/screen_stand_gen.h"
#include "screens/screen_timer_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_TUYA_HOME_OS_GEN_H*/