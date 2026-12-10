/**
 * @file tuya_home_os_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "tuya_home_os.h"

#if defined(LV_USE_XML) && LV_USE_XML
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void check_font(lv_font_t ** font, const char * name);

/**********************
 *  STATIC VARIABLES
 **********************/

static uint32_t tuya_home_os_target = TUYA_HOME_OS_COMPILE_TARGET;

/*----------------
 * Translations
 *----------------*/

#ifndef LV_EDITOR_PREVIEW
    static const char * translation_languages[] = {"en", "de", NULL};
    static const char * translation_tags[] = {"dog", "cat", "house", NULL};
    static const char * translation_texts[] = {
        "This is a dog", "Das ist ein Hund", /* dog */
        "A curious little cat", "Eine neugierige kleine Katze", /* cat */
        "The house is cozy and warm", "Das Haus ist gemütlich und warm", /* house */
    };
#endif

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

lv_obj_t * screen_ai_rabbit = NULL;
lv_obj_t * screen_browser = NULL;
lv_obj_t * screen_calc = NULL;
lv_obj_t * screen_calendar = NULL;
lv_obj_t * screen_climate = NULL;
lv_obj_t * screen_confirm = NULL;
lv_obj_t * screen_dimmer = NULL;
lv_obj_t * screen_energy = NULL;
lv_obj_t * screen_home = NULL;
lv_obj_t * screen_home_2 = NULL;
lv_obj_t * screen_lock = NULL;
lv_obj_t * screen_news = NULL;
lv_obj_t * screen_notes = NULL;
lv_obj_t * screen_paint = NULL;
lv_obj_t * screen_pcb_led = NULL;
lv_obj_t * screen_quick = NULL;
lv_obj_t * screen_radar = NULL;
lv_obj_t * screen_settings = NULL;
lv_obj_t * screen_stand = NULL;
lv_obj_t * screen_timer = NULL;

/*----------------
 * Fonts
 *----------------*/

lv_font_t * font_serif_96;
extern lv_font_t font_serif_96_data;
lv_font_t * font_serif_64;
extern lv_font_t font_serif_64_data;
lv_font_t * font_serif_32;
extern lv_font_t font_serif_32_data;
lv_font_t * font_body_14;
extern lv_font_t font_body_14_data;
lv_font_t * font_body_16;
extern lv_font_t font_body_16_data;
lv_font_t * font_h3;
extern lv_font_t font_h3_data;
lv_font_t * font_micro;
extern lv_font_t font_micro_data;

/*----------------
 * Images
 *----------------*/

/* Targets: any */
const void * icon_back = NULL;
extern const void * icon_back_data;
const void * icon_timer = NULL;
extern const void * icon_timer_data;
const void * icon_calendar = NULL;
extern const void * icon_calendar_data;
const void * icon_radar = NULL;
extern const void * icon_radar_data;
const void * icon_cpu = NULL;
extern const void * icon_cpu_data;
const void * icon_globe = NULL;
extern const void * icon_globe_data;
const void * icon_brush = NULL;
extern const void * icon_brush_data;
const void * icon_file_text = NULL;
extern const void * icon_file_text_data;
const void * icon_calculator = NULL;
extern const void * icon_calculator_data;
const void * icon_newspaper = NULL;
extern const void * icon_newspaper_data;
const void * icon_lamp = NULL;
extern const void * icon_lamp_data;
const void * icon_thermometer = NULL;
extern const void * icon_thermometer_data;
const void * icon_zap = NULL;
extern const void * icon_zap_data;
const void * icon_lock = NULL;
extern const void * icon_lock_data;
const void * icon_settings = NULL;
extern const void * icon_settings_data;
const void * icon_mic = NULL;
extern const void * icon_mic_data;
const void * icon_sun = NULL;
extern const void * icon_sun_data;
const void * photo_1 = NULL;
extern const void * photo_1_data;
const void * photo_2 = NULL;
extern const void * photo_2_data;
const void * photo_3 = NULL;
extern const void * photo_3_data;

/*----------------
 * Global styles
 *----------------*/

lv_style_t style_scr;
lv_style_t style_scr_dark;
lv_style_t style_card;
lv_style_t style_card_dark;
lv_style_t style_card_pressed;
lv_style_t style_subtle;
lv_style_t style_subtle_dark;
lv_style_t style_pcb_board;
lv_style_t style_pill_jet;
lv_style_t style_pill_jet_dark;
lv_style_t style_pill_cobalt;
lv_style_t style_pill_coral;
lv_style_t style_pill_ghost;
lv_style_t style_pill_ghost_dark;
lv_style_t style_pill_pressed;
lv_style_t style_txt_hero;
lv_style_t style_txt_hero_dark;
lv_style_t style_txt_stat;
lv_style_t style_txt_stat_dark;
lv_style_t style_txt_h3;
lv_style_t style_txt_h3_dark;
lv_style_t style_txt_body;
lv_style_t style_txt_body_dark;
lv_style_t style_txt_body_md;
lv_style_t style_txt_body_md_dark;
lv_style_t style_txt_dark;
lv_style_t style_txt_h2;
lv_style_t style_txt_sub;
lv_style_t style_txt_sub_dark;
lv_style_t style_txt_muted;
lv_style_t style_txt_muted_dark;
lv_style_t style_txt_cobalt;
lv_style_t style_txt_cobalt_dark;
lv_style_t style_txt_coral;
lv_style_t style_txt_emerald;
lv_style_t style_txt_ochre;
lv_style_t style_txt_white;
lv_style_t style_txt_white_hero;
lv_style_t style_txt_white_body;
lv_style_t style_txt_pcb;
lv_style_t style_clean;
lv_style_t style_switch_track;
lv_style_t style_switch_track_on;
lv_style_t style_switch_knob;
lv_style_t style_txt_clock_96;
lv_style_t style_txt_clock_colon;
lv_style_t style_glass;
lv_style_t style_glass_dark;
lv_style_t style_float;
lv_style_t style_press;
lv_style_t style_txt_display;
lv_style_t style_txt_h1;
lv_style_t style_txt_caption;
lv_style_t style_txt_caption_dark;
lv_style_t style_face_card;
lv_style_t style_face_caption;
lv_style_t style_face_scrim;
lv_style_t style_cal_text;
lv_style_t style_cal_text_dark;

/*----------------
 * Subjects
 *----------------*/

lv_subject_t * subject_theme_dark;
lv_subject_t * subject_accent_idx;
lv_subject_t * subject_backlight;
lv_subject_t * subject_volume;
lv_subject_t * subject_wifi_on;
lv_subject_t * subject_ble_on;
lv_subject_t * subject_reduce_motion;
lv_subject_t * subject_large_text;
lv_subject_t * subject_notes_dictating;
lv_subject_t * subject_haptics_on;
lv_subject_t * subject_lock_wp;
lv_subject_t * subject_lock_clock_style;
lv_subject_t * subject_pomo_min;
lv_subject_t * subject_pomo_running;
lv_subject_t * subject_countdown_min;
lv_subject_t * subject_led_io4;
lv_subject_t * subject_led_io7;
lv_subject_t * subject_led_io12;
lv_subject_t * subject_led_rgb;
lv_subject_t * subject_led_pwm;
lv_subject_t * subject_led_on;
lv_subject_t * subject_led_level;
lv_subject_t * subject_led_mode;
lv_subject_t * subject_rf_filter;
lv_subject_t * subject_rf_name;
lv_subject_t * subject_rf_rssi;
lv_subject_t * subject_rf_mac;
lv_subject_t * subject_living_on;
lv_subject_t * subject_living_pct;
lv_subject_t * subject_living_kelvin;
lv_subject_t * subject_climate_temp10;
lv_subject_t * subject_ai_skin;
lv_subject_t * subject_ai_talking;
lv_subject_t * subject_ai_reply;
lv_subject_t * subject_calc_expr;
lv_subject_t * subject_calc_display;
lv_subject_t * subject_browser_state;
lv_subject_t * subject_stand_mode;
lv_subject_t * subject_muted;
lv_subject_t * subject_time_24h;
lv_subject_t * subject_hh;
lv_subject_t * subject_mm;
lv_subject_t * subject_ampm;
lv_subject_t * subject_time_str;
lv_subject_t * subject_news_1;
lv_subject_t * subject_news_2;
lv_subject_t * subject_news_3;
lv_subject_t * subject_news_body;
lv_subject_t * subject_energy_w;
lv_subject_t * subject_energy_kwh10;
lv_subject_t * subject_quote;
lv_subject_t * subject_quote_author;
lv_subject_t * subject_lock_photo_idx;
lv_subject_t * subject_timer_remain;
lv_subject_t * subject_timer_total;
lv_subject_t * subject_timer_custom_open;
lv_subject_t * subject_timer_h;
lv_subject_t * subject_timer_m;
lv_subject_t * subject_timer_s;
lv_subject_t * subject_timer_label;
lv_subject_t * subject_date_str;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void tuya_home_os_init_gen(const char * asset_path)
{
    /* When running from the editor the theme set from the XML should overwrite this */
#if !defined(LV_EDITOR_PREVIEW)
#if LV_USE_THEME_SIMPLE
    lv_display_t * disp = lv_display_get_default();
    lv_theme_t * th = lv_theme_simple_init(disp);
    lv_display_set_theme(disp, th);
#else
    LV_LOG_WARN("Simple theme is selected in project.xml but LV_USE_THEME_SIMPLE is disabled");
#endif
#endif /*LV_EDITOR_PREVIEW*/


    /*----------------
     * Fonts
     *----------------*/

    /* Targets: any */

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        if (!font_serif_96) {
            /* font_serif_96 */
            /* get font 'font_serif_96' from a C array */
            font_serif_96 = &font_serif_96_data;

        }
        if (!font_serif_64) {
            /* font_serif_64 */
            /* get font 'font_serif_64' from a C array */
            font_serif_64 = &font_serif_64_data;

        }
        if (!font_serif_32) {
            /* font_serif_32 */
            /* get font 'font_serif_32' from a C array */
            font_serif_32 = &font_serif_32_data;

        }
        if (!font_body_14) {
            /* font_body_14 */
            /* get font 'font_body_14' from a C array */
            font_body_14 = &font_body_14_data;

        }
        if (!font_body_16) {
            /* font_body_16 */
            /* get font 'font_body_16' from a C array */
            font_body_16 = &font_body_16_data;

        }
        if (!font_h3) {
            /* font_h3 */
            /* get font 'font_h3' from a C array */
            font_h3 = &font_h3_data;

        }
        if (!font_micro) {
            /* font_micro */
            /* get font 'font_micro' from a C array */
            font_micro = &font_micro_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/

    /* Targets: any */
    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        /* icon_back */
        if (!icon_back) {
            icon_back = &icon_back_data;
        }
        /* icon_timer */
        if (!icon_timer) {
            icon_timer = &icon_timer_data;
        }
        /* icon_calendar */
        if (!icon_calendar) {
            icon_calendar = &icon_calendar_data;
        }
        /* icon_radar */
        if (!icon_radar) {
            icon_radar = &icon_radar_data;
        }
        /* icon_cpu */
        if (!icon_cpu) {
            icon_cpu = &icon_cpu_data;
        }
        /* icon_globe */
        if (!icon_globe) {
            icon_globe = &icon_globe_data;
        }
        /* icon_brush */
        if (!icon_brush) {
            icon_brush = &icon_brush_data;
        }
        /* icon_file_text */
        if (!icon_file_text) {
            icon_file_text = &icon_file_text_data;
        }
        /* icon_calculator */
        if (!icon_calculator) {
            icon_calculator = &icon_calculator_data;
        }
        /* icon_newspaper */
        if (!icon_newspaper) {
            icon_newspaper = &icon_newspaper_data;
        }
        /* icon_lamp */
        if (!icon_lamp) {
            icon_lamp = &icon_lamp_data;
        }
        /* icon_thermometer */
        if (!icon_thermometer) {
            icon_thermometer = &icon_thermometer_data;
        }
        /* icon_zap */
        if (!icon_zap) {
            icon_zap = &icon_zap_data;
        }
        /* icon_lock */
        if (!icon_lock) {
            icon_lock = &icon_lock_data;
        }
        /* icon_settings */
        if (!icon_settings) {
            icon_settings = &icon_settings_data;
        }
        /* icon_mic */
        if (!icon_mic) {
            icon_mic = &icon_mic_data;
        }
        /* icon_sun */
        if (!icon_sun) {
            icon_sun = &icon_sun_data;
        }
        /* photo_1 */
        if (!photo_1) {
            photo_1 = &photo_1_data;
        }
        /* photo_2 */
        if (!photo_2) {
            photo_2 = &photo_2_data;
        }
        /* photo_3 */
        if (!photo_3) {
            photo_3 = &photo_3_data;
        }
    }
    #endif

    /*----------------
     * Global styles
     *----------------*/

    static bool style_inited = false;

    if (!style_inited) {
        static const lv_style_prop_t style_card_trans_props[] = {LV_STYLE_BG_COLOR, LV_STYLE_BORDER_COLOR, 0};
        static lv_style_transition_dsc_t style_card_trans_dsc;
        static const lv_style_prop_t style_pill_jet_trans_props[] = {LV_STYLE_BG_OPA, 0};
        static lv_style_transition_dsc_t style_pill_jet_trans_dsc;


        /*Init all styles*/
        lv_style_init(&style_scr);
        lv_style_init(&style_scr_dark);
        lv_style_init(&style_card);
        lv_style_init(&style_card_dark);
        lv_style_init(&style_card_pressed);
        lv_style_init(&style_subtle);
        lv_style_init(&style_subtle_dark);
        lv_style_init(&style_pcb_board);
        lv_style_init(&style_pill_jet);
        lv_style_init(&style_pill_jet_dark);
        lv_style_init(&style_pill_cobalt);
        lv_style_init(&style_pill_coral);
        lv_style_init(&style_pill_ghost);
        lv_style_init(&style_pill_ghost_dark);
        lv_style_init(&style_pill_pressed);
        lv_style_init(&style_txt_hero);
        lv_style_init(&style_txt_hero_dark);
        lv_style_init(&style_txt_stat);
        lv_style_init(&style_txt_stat_dark);
        lv_style_init(&style_txt_h3);
        lv_style_init(&style_txt_h3_dark);
        lv_style_init(&style_txt_body);
        lv_style_init(&style_txt_body_dark);
        lv_style_init(&style_txt_body_md);
        lv_style_init(&style_txt_body_md_dark);
        lv_style_init(&style_txt_dark);
        lv_style_init(&style_txt_h2);
        lv_style_init(&style_txt_sub);
        lv_style_init(&style_txt_sub_dark);
        lv_style_init(&style_txt_muted);
        lv_style_init(&style_txt_muted_dark);
        lv_style_init(&style_txt_cobalt);
        lv_style_init(&style_txt_cobalt_dark);
        lv_style_init(&style_txt_coral);
        lv_style_init(&style_txt_emerald);
        lv_style_init(&style_txt_ochre);
        lv_style_init(&style_txt_white);
        lv_style_init(&style_txt_white_hero);
        lv_style_init(&style_txt_white_body);
        lv_style_init(&style_txt_pcb);
        lv_style_init(&style_clean);
        lv_style_init(&style_switch_track);
        lv_style_init(&style_switch_track_on);
        lv_style_init(&style_switch_knob);
        lv_style_init(&style_txt_clock_96);
        lv_style_init(&style_txt_clock_colon);
        lv_style_init(&style_glass);
        lv_style_init(&style_glass_dark);
        lv_style_init(&style_float);
        lv_style_init(&style_press);
        lv_style_init(&style_txt_display);
        lv_style_init(&style_txt_h1);
        lv_style_init(&style_txt_caption);
        lv_style_init(&style_txt_caption_dark);
        lv_style_init(&style_face_card);
        lv_style_init(&style_face_caption);
        lv_style_init(&style_face_scrim);
        lv_style_init(&style_cal_text);
        lv_style_init(&style_cal_text_dark);

        lv_style_set_bg_color(&style_scr, COL_BG_LIGHT);
        lv_style_set_bg_opa(&style_scr, (255 * 100 / 100));
        lv_style_set_text_color(&style_scr, COL_INK_LIGHT);
        lv_style_set_text_font(&style_scr, font_body_14);
        lv_style_set_pad_left(&style_scr, SPACE_MD);
        lv_style_set_pad_right(&style_scr, SPACE_MD);
        lv_style_set_pad_top(&style_scr, SPACE_SM);
        lv_style_set_pad_bottom(&style_scr, SPACE_SM);
        lv_style_set_bg_color(&style_scr_dark, COL_BG_DARK);
        lv_style_set_text_color(&style_scr_dark, COL_INK_DARK);
        lv_style_set_bg_color(&style_card, COL_SURFACE_LIGHT);
        lv_style_set_bg_opa(&style_card, (255 * 100 / 100));
        lv_style_set_radius(&style_card, RADIUS_CARD);
        lv_style_set_border_width(&style_card, HAIRLINE);
        lv_style_set_border_color(&style_card, COL_BORDER_LIGHT);
        lv_style_set_pad_all(&style_card, SPACE_MD);
        lv_style_transition_dsc_init(&style_card_trans_dsc, style_card_trans_props, lv_anim_path_ease_out, 180, 0, NULL);
        lv_style_set_transition(&style_card, &style_card_trans_dsc);
        lv_style_set_bg_color(&style_card_dark, COL_SURFACE_DARK);
        lv_style_set_border_color(&style_card_dark, COL_BORDER_DARK);
        lv_style_set_bg_opa(&style_card_pressed, (255 * 80 / 100));
        lv_style_set_border_color(&style_card_pressed, COL_COBALT);
        lv_style_set_bg_color(&style_subtle, COL_SUBTLE_LIGHT);
        lv_style_set_bg_opa(&style_subtle, (255 * 100 / 100));
        lv_style_set_radius(&style_subtle, RADIUS_MD);
        lv_style_set_border_width(&style_subtle, HAIRLINE);
        lv_style_set_border_color(&style_subtle, COL_BORDER_LIGHT);
        lv_style_set_pad_all(&style_subtle, SPACE_SM);
        lv_style_set_bg_color(&style_subtle_dark, COL_SUBTLE_DARK);
        lv_style_set_border_color(&style_subtle_dark, COL_BORDER_DARK);
        lv_style_set_bg_color(&style_pcb_board, COL_PCB_MASK);
        lv_style_set_bg_opa(&style_pcb_board, (255 * 100 / 100));
        lv_style_set_radius(&style_pcb_board, RADIUS_CARD);
        lv_style_set_border_width(&style_pcb_board, HAIRLINE);
        lv_style_set_border_color(&style_pcb_board, COL_PCB_BORDER);
        lv_style_set_pad_all(&style_pcb_board, SPACE_SM);
        lv_style_set_bg_color(&style_pill_jet, COL_INK_LIGHT);
        lv_style_set_bg_opa(&style_pill_jet, (255 * 100 / 100));
        lv_style_set_radius(&style_pill_jet, RADIUS_SM);
        lv_style_set_border_width(&style_pill_jet, 0);
        lv_style_set_pad_left(&style_pill_jet, SPACE_MD);
        lv_style_set_pad_right(&style_pill_jet, SPACE_MD);
        lv_style_set_pad_top(&style_pill_jet, SPACE_XS);
        lv_style_set_pad_bottom(&style_pill_jet, SPACE_XS);
        lv_style_transition_dsc_init(&style_pill_jet_trans_dsc, style_pill_jet_trans_props, lv_anim_path_ease_out, 120, 0, NULL);
        lv_style_set_transition(&style_pill_jet, &style_pill_jet_trans_dsc);
        lv_style_set_bg_color(&style_pill_jet_dark, COL_INK_DARK);
        lv_style_set_bg_color(&style_pill_cobalt, COL_COBALT);
        lv_style_set_bg_opa(&style_pill_cobalt, (255 * 100 / 100));
        lv_style_set_radius(&style_pill_cobalt, RADIUS_SM);
        lv_style_set_border_width(&style_pill_cobalt, 0);
        lv_style_set_pad_left(&style_pill_cobalt, SPACE_MD);
        lv_style_set_pad_right(&style_pill_cobalt, SPACE_MD);
        lv_style_set_pad_top(&style_pill_cobalt, SPACE_XS);
        lv_style_set_pad_bottom(&style_pill_cobalt, SPACE_XS);
        lv_style_set_bg_color(&style_pill_coral, COL_CORAL);
        lv_style_set_bg_opa(&style_pill_coral, (255 * 100 / 100));
        lv_style_set_radius(&style_pill_coral, RADIUS_SM);
        lv_style_set_border_width(&style_pill_coral, 0);
        lv_style_set_pad_left(&style_pill_coral, SPACE_MD);
        lv_style_set_pad_right(&style_pill_coral, SPACE_MD);
        lv_style_set_pad_top(&style_pill_coral, SPACE_XS);
        lv_style_set_pad_bottom(&style_pill_coral, SPACE_XS);
        lv_style_set_bg_color(&style_pill_ghost, COL_SURFACE_LIGHT);
        lv_style_set_bg_opa(&style_pill_ghost, (255 * 100 / 100));
        lv_style_set_radius(&style_pill_ghost, RADIUS_SM);
        lv_style_set_border_width(&style_pill_ghost, HAIRLINE);
        lv_style_set_border_color(&style_pill_ghost, COL_BORDER_LIGHT);
        lv_style_set_pad_left(&style_pill_ghost, SPACE_SM);
        lv_style_set_pad_right(&style_pill_ghost, SPACE_SM);
        lv_style_set_pad_top(&style_pill_ghost, SPACE_XS);
        lv_style_set_pad_bottom(&style_pill_ghost, SPACE_XS);
        lv_style_set_bg_color(&style_pill_ghost_dark, COL_SURFACE_DARK);
        lv_style_set_border_color(&style_pill_ghost_dark, COL_BORDER_DARK);
        lv_style_set_bg_opa(&style_pill_pressed, (255 * 72 / 100));
        lv_style_set_text_font(&style_txt_hero, font_serif_64);
        lv_style_set_text_letter_space(&style_txt_hero, -1);
        lv_style_set_text_color(&style_txt_hero_dark, COL_INK_DARK);
        lv_style_set_text_font(&style_txt_stat, font_serif_32);
        lv_style_set_text_letter_space(&style_txt_stat, -1);
        lv_style_set_text_color(&style_txt_stat_dark, COL_INK_DARK);
        lv_style_set_text_font(&style_txt_h3, font_h3);
        lv_style_set_text_color(&style_txt_h3_dark, COL_INK_DARK);
        lv_style_set_text_font(&style_txt_body, font_body_14);
        lv_style_set_text_color(&style_txt_body_dark, COL_INK_DARK);
        lv_style_set_text_color(&style_txt_body_md, COL_INK_LIGHT);
        lv_style_set_text_font(&style_txt_body_md, font_body_16);
        lv_style_set_text_color(&style_txt_body_md_dark, COL_INK_DARK);
        lv_style_set_text_color(&style_txt_dark, COL_INK_DARK);
        lv_style_set_text_color(&style_txt_h2, COL_INK_LIGHT);
        lv_style_set_text_font(&style_txt_h2, font_serif_32);
        lv_style_set_text_color(&style_txt_sub, COL_SUB_LIGHT);
        lv_style_set_text_font(&style_txt_sub, font_micro);
        lv_style_set_text_color(&style_txt_sub_dark, COL_SUB_DARK);
        lv_style_set_text_color(&style_txt_muted, COL_MUTED_LIGHT);
        lv_style_set_text_font(&style_txt_muted, font_micro);
        lv_style_set_text_color(&style_txt_muted_dark, COL_MUTED_DARK);
        lv_style_set_text_color(&style_txt_cobalt, COL_COBALT);
        lv_style_set_text_font(&style_txt_cobalt, font_micro);
        lv_style_set_text_color(&style_txt_cobalt_dark, COL_COBALT_DARK);
        lv_style_set_text_color(&style_txt_coral, COL_CORAL);
        lv_style_set_text_font(&style_txt_coral, font_micro);
        lv_style_set_text_color(&style_txt_emerald, COL_EMERALD);
        lv_style_set_text_font(&style_txt_emerald, font_micro);
        lv_style_set_text_color(&style_txt_ochre, COL_OCHRE);
        lv_style_set_text_font(&style_txt_ochre, font_micro);
        lv_style_set_text_color(&style_txt_white, COL_WHITE);
        lv_style_set_text_font(&style_txt_white, font_micro);
        lv_style_set_text_color(&style_txt_white_hero, COL_WHITE);
        lv_style_set_text_font(&style_txt_white_hero, font_serif_64);
        lv_style_set_text_letter_space(&style_txt_white_hero, -1);
        lv_style_set_text_color(&style_txt_white_body, COL_WHITE);
        lv_style_set_text_font(&style_txt_white_body, font_body_14);
        lv_style_set_text_color(&style_txt_pcb, COL_PCB_SILK);
        lv_style_set_text_font(&style_txt_pcb, font_micro);
        lv_style_set_bg_opa(&style_clean, 0);
        lv_style_set_border_width(&style_clean, 0);
        lv_style_set_pad_all(&style_clean, 0);
        lv_style_set_bg_color(&style_switch_track, COL_BORDER_LIGHT);
        lv_style_set_bg_opa(&style_switch_track, (255 * 100 / 100));
        lv_style_set_radius(&style_switch_track, RADIUS_PILL);
        lv_style_set_border_width(&style_switch_track, 0);
        lv_style_set_bg_color(&style_switch_track_on, COL_EMERALD);
        lv_style_set_bg_opa(&style_switch_track_on, (255 * 100 / 100));
        lv_style_set_bg_color(&style_switch_knob, lv_color_hex(0xFFFFFF));
        lv_style_set_radius(&style_switch_knob, RADIUS_PILL);
        lv_style_set_pad_all(&style_switch_knob, 2);
        lv_style_set_shadow_width(&style_switch_knob, 0);
        lv_style_set_text_font(&style_txt_clock_96, font_serif_96);
        lv_style_set_text_letter_space(&style_txt_clock_96, -6);
        lv_style_set_text_font(&style_txt_clock_colon, font_serif_32);
        lv_style_set_text_color(&style_txt_clock_colon, COL_COBALT);
        lv_style_set_bg_color(&style_glass, lv_color_hex(0xFFFFFF));
        lv_style_set_bg_opa(&style_glass, (255 * 26 / 100));
        lv_style_set_radius(&style_glass, RADIUS_CARD);
        lv_style_set_border_width(&style_glass, 1);
        lv_style_set_border_color(&style_glass, lv_color_hex(0xFFFFFF));
        lv_style_set_border_opa(&style_glass, (255 * 30 / 100));
        lv_style_set_pad_all(&style_glass, 12);
        lv_style_set_shadow_width(&style_glass, 24);
        lv_style_set_shadow_opa(&style_glass, (255 * 25 / 100));
        lv_style_set_shadow_offset_y(&style_glass, 8);
        lv_style_set_bg_color(&style_glass_dark, lv_color_hex(0x0E0E12));
        lv_style_set_bg_opa(&style_glass_dark, (255 * 62 / 100));
        lv_style_set_shadow_width(&style_float, 18);
        lv_style_set_shadow_opa(&style_float, (255 * 18 / 100));
        lv_style_set_shadow_offset_y(&style_float, 6);
        lv_style_set_shadow_color(&style_float, lv_color_hex(0x111113));
        lv_style_set_transform_width(&style_press, -5);
        lv_style_set_transform_height(&style_press, -5);
        lv_style_set_opa(&style_press, (255 * 92 / 100));
        lv_style_set_text_font(&style_txt_display, font_serif_96);
        lv_style_set_text_letter_space(&style_txt_display, -6);
        lv_style_set_text_font(&style_txt_h1, font_serif_64);
        lv_style_set_text_letter_space(&style_txt_h1, -2);
        lv_style_set_text_font(&style_txt_caption, font_micro);
        lv_style_set_text_letter_space(&style_txt_caption, 3);
        lv_style_set_text_color(&style_txt_caption, COL_MUTED_LIGHT);
        lv_style_set_text_color(&style_txt_caption_dark, COL_MUTED_DARK);
        lv_style_set_radius(&style_face_card, RADIUS_CARD);
        lv_style_set_clip_corner(&style_face_card, true);
        lv_style_set_border_width(&style_face_card, 0);
        lv_style_set_pad_all(&style_face_card, 12);
        lv_style_set_text_font(&style_face_caption, font_micro);
        lv_style_set_text_letter_space(&style_face_caption, 2);
        lv_style_set_bg_color(&style_face_scrim, COL_BLACK);
        lv_style_set_bg_opa(&style_face_scrim, (255 * 38 / 100));
        lv_style_set_border_width(&style_face_scrim, 0);
        lv_style_set_text_color(&style_cal_text, COL_SUB_LIGHT);
        lv_style_set_text_color(&style_cal_text_dark, COL_INK_DARK);

        style_inited = true;
    }

    /*----------------
     * Subjects
     *----------------*/
    subject_theme_dark = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_theme_dark, 0);
    lv_subject_set_max_value_int(subject_theme_dark, 1);
    lv_subject_set_int(subject_theme_dark, 0);
    subject_accent_idx = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_accent_idx, 0);
    lv_subject_set_max_value_int(subject_accent_idx, 3);
    lv_subject_set_int(subject_accent_idx, 0);
    subject_backlight = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_backlight, 20);
    lv_subject_set_max_value_int(subject_backlight, 100);
    lv_subject_set_int(subject_backlight, 95);
    subject_volume = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_volume, 0);
    lv_subject_set_max_value_int(subject_volume, 100);
    lv_subject_set_int(subject_volume, 70);
    subject_wifi_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_wifi_on, 0);
    lv_subject_set_max_value_int(subject_wifi_on, 1);
    lv_subject_set_int(subject_wifi_on, 1);
    subject_ble_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_ble_on, 0);
    lv_subject_set_max_value_int(subject_ble_on, 1);
    lv_subject_set_int(subject_ble_on, 1);
    subject_reduce_motion = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_reduce_motion, 0);
    lv_subject_set_max_value_int(subject_reduce_motion, 1);
    lv_subject_set_int(subject_reduce_motion, 0);
    subject_large_text = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_large_text, 0);
    lv_subject_set_max_value_int(subject_large_text, 1);
    lv_subject_set_int(subject_large_text, 0);
    subject_notes_dictating = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_notes_dictating, 0);
    lv_subject_set_max_value_int(subject_notes_dictating, 1);
    lv_subject_set_int(subject_notes_dictating, 0);
    subject_haptics_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_haptics_on, 0);
    lv_subject_set_max_value_int(subject_haptics_on, 1);
    lv_subject_set_int(subject_haptics_on, 1);
    subject_lock_wp = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_lock_wp, 0);
    lv_subject_set_max_value_int(subject_lock_wp, 5);
    lv_subject_set_int(subject_lock_wp, 0);
    subject_lock_clock_style = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_lock_clock_style, 0);
    lv_subject_set_max_value_int(subject_lock_clock_style, 13);
    lv_subject_set_int(subject_lock_clock_style, 0);
    subject_pomo_min = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_pomo_min, 1);
    lv_subject_set_max_value_int(subject_pomo_min, 180);
    lv_subject_set_int(subject_pomo_min, 25);
    subject_pomo_running = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_pomo_running, 0);
    lv_subject_set_max_value_int(subject_pomo_running, 1);
    lv_subject_set_int(subject_pomo_running, 0);
    subject_countdown_min = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_countdown_min, 1);
    lv_subject_set_max_value_int(subject_countdown_min, 90);
    lv_subject_set_int(subject_countdown_min, 5);
    subject_led_io4 = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_led_io4, 0);
    lv_subject_set_max_value_int(subject_led_io4, 1);
    lv_subject_set_int(subject_led_io4, 1);
    subject_led_io7 = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_led_io7, 0);
    lv_subject_set_max_value_int(subject_led_io7, 1);
    lv_subject_set_int(subject_led_io7, 1);
    subject_led_io12 = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_led_io12, 0);
    lv_subject_set_max_value_int(subject_led_io12, 1);
    lv_subject_set_int(subject_led_io12, 0);
    subject_led_rgb = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_led_rgb, 0);
    lv_subject_set_max_value_int(subject_led_rgb, 1);
    lv_subject_set_int(subject_led_rgb, 1);
    subject_led_pwm = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_led_pwm, 10);
    lv_subject_set_max_value_int(subject_led_pwm, 100);
    lv_subject_set_int(subject_led_pwm, 85);
    subject_led_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_led_on, 0);
    lv_subject_set_max_value_int(subject_led_on, 1);
    lv_subject_set_int(subject_led_on, 1);
    subject_led_level = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_led_level, 5);
    lv_subject_set_max_value_int(subject_led_level, 100);
    lv_subject_set_int(subject_led_level, 70);
    subject_led_mode = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_led_mode, 0);
    lv_subject_set_max_value_int(subject_led_mode, 3);
    lv_subject_set_int(subject_led_mode, 0);
    subject_rf_filter = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_rf_filter, 0);
    lv_subject_set_max_value_int(subject_rf_filter, 2);
    lv_subject_set_int(subject_rf_filter, 0);
    static char subject_rf_name_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_rf_name_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_rf_name = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_rf_name, subject_rf_name_buf, subject_rf_name_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_rf_name, "AirPods Pro 2");
    static char subject_rf_rssi_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_rf_rssi_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_rf_rssi = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_rf_rssi, subject_rf_rssi_buf, subject_rf_rssi_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_rf_rssi, "-44 dBm • CH 37");
    static char subject_rf_mac_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_rf_mac_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_rf_mac = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_rf_mac, subject_rf_mac_buf, subject_rf_mac_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_rf_mac, "AC:DE:48:90:12");
    subject_living_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_living_on, 0);
    lv_subject_set_max_value_int(subject_living_on, 1);
    lv_subject_set_int(subject_living_on, 1);
    subject_living_pct = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_living_pct, 0);
    lv_subject_set_max_value_int(subject_living_pct, 100);
    lv_subject_set_int(subject_living_pct, 68);
    subject_living_kelvin = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_living_kelvin, 0);
    lv_subject_set_max_value_int(subject_living_kelvin, 3);
    lv_subject_set_int(subject_living_kelvin, 1);
    subject_climate_temp10 = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_climate_temp10, 160);
    lv_subject_set_max_value_int(subject_climate_temp10, 300);
    lv_subject_set_int(subject_climate_temp10, 225);
    subject_ai_skin = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_ai_skin, 0);
    lv_subject_set_max_value_int(subject_ai_skin, 3);
    lv_subject_set_int(subject_ai_skin, 0);
    subject_ai_talking = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_ai_talking, 0);
    lv_subject_set_max_value_int(subject_ai_talking, 1);
    lv_subject_set_int(subject_ai_talking, 0);
    static char subject_ai_reply_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_ai_reply_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_ai_reply = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_ai_reply, subject_ai_reply_buf, subject_ai_reply_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_ai_reply, "Namaste! Tap any quick action to control PCB LEDs, Timer, or RF Radar.");
    static char subject_calc_expr_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_calc_expr_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_calc_expr = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_calc_expr, subject_calc_expr_buf, subject_calc_expr_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_calc_expr, "5 + 6");
    static char subject_calc_display_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_calc_display_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_calc_display = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_calc_display, subject_calc_display_buf, subject_calc_display_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_calc_display, "11");
    subject_browser_state = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_browser_state, 0);
    lv_subject_set_max_value_int(subject_browser_state, 2);
    lv_subject_set_int(subject_browser_state, 0);
    subject_stand_mode = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_stand_mode, 0);
    lv_subject_set_max_value_int(subject_stand_mode, 2);
    lv_subject_set_int(subject_stand_mode, 0);
    subject_muted = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_muted, 0);
    lv_subject_set_max_value_int(subject_muted, 1);
    lv_subject_set_int(subject_muted, 0);
    subject_time_24h = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_time_24h, 0);
    lv_subject_set_max_value_int(subject_time_24h, 1);
    lv_subject_set_int(subject_time_24h, 0);
    static char subject_hh_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_hh_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_hh = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_hh, subject_hh_buf, subject_hh_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_hh, "10");
    static char subject_mm_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_mm_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_mm = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_mm, subject_mm_buf, subject_mm_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_mm, "23");
    static char subject_ampm_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_ampm_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_ampm = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_ampm, subject_ampm_buf, subject_ampm_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_ampm, "PM");
    static char subject_time_str_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_time_str_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_time_str = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_time_str, subject_time_str_buf, subject_time_str_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_time_str, "10:23");
    static char subject_news_1_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_news_1_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_news_1 = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_news_1, subject_news_1_buf, subject_news_1_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_news_1, "");
    static char subject_news_2_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_news_2_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_news_2 = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_news_2, subject_news_2_buf, subject_news_2_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_news_2, "");
    static char subject_news_3_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_news_3_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_news_3 = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_news_3, subject_news_3_buf, subject_news_3_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_news_3, "");
    static char subject_news_body_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_news_body_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_news_body = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_news_body, subject_news_body_buf, subject_news_body_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_news_body, "");
    subject_energy_w = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_energy_w, 0);
    lv_subject_set_max_value_int(subject_energy_w, 5000);
    lv_subject_set_int(subject_energy_w, 184);
    subject_energy_kwh10 = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_energy_kwh10, 0);
    lv_subject_set_max_value_int(subject_energy_kwh10, 100000);
    lv_subject_set_int(subject_energy_kwh10, 1420);
    static char subject_quote_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_quote_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_quote = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_quote, subject_quote_buf, subject_quote_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_quote, "Simplicity is the soul of efficiency.");
    static char subject_quote_author_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_quote_author_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_quote_author = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_quote_author, subject_quote_author_buf, subject_quote_author_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_quote_author, "AUSTIN FREEMAN");
    subject_lock_photo_idx = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_lock_photo_idx, 0);
    lv_subject_set_max_value_int(subject_lock_photo_idx, 3);
    lv_subject_set_int(subject_lock_photo_idx, 0);
    subject_timer_remain = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_timer_remain, 0);
    lv_subject_set_max_value_int(subject_timer_remain, 10800);
    lv_subject_set_int(subject_timer_remain, 1500);
    subject_timer_total = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_timer_total, 0);
    lv_subject_set_max_value_int(subject_timer_total, 10800);
    lv_subject_set_int(subject_timer_total, 1500);
    subject_timer_custom_open = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_timer_custom_open, 0);
    lv_subject_set_max_value_int(subject_timer_custom_open, 1);
    lv_subject_set_int(subject_timer_custom_open, 0);
    subject_timer_h = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_timer_h, 0);
    lv_subject_set_max_value_int(subject_timer_h, 3);
    lv_subject_set_int(subject_timer_h, 0);
    subject_timer_m = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_timer_m, 0);
    lv_subject_set_max_value_int(subject_timer_m, 59);
    lv_subject_set_int(subject_timer_m, 25);
    subject_timer_s = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_timer_s, 0);
    lv_subject_set_max_value_int(subject_timer_s, 59);
    lv_subject_set_int(subject_timer_s, 0);
    static char subject_timer_label_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_timer_label_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_timer_label = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_timer_label, subject_timer_label_buf, subject_timer_label_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_timer_label, "25:00");
    static char subject_date_str_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_date_str_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_date_str = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_date_str, subject_date_str_buf, subject_date_str_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_date_str, "WED • 09 DEC");

    /*----------------
     * Translations
     *----------------*/

    #ifndef LV_EDITOR_PREVIEW
        lv_translation_add_static(translation_languages, translation_tags, translation_texts);
        lv_translation_set_language(translation_languages[0]);
    #endif

#if defined(LV_USE_XML) && LV_USE_XML
    /* Register widgets */

    /* Check all fonts / default if needed. This prevents fonts that are used in one target but
       defined in another from causing assertion failures during rendering of the Preview. */
    check_font(&font_serif_96, "font_serif_96");
    check_font(&font_serif_64, "font_serif_64");
    check_font(&font_serif_32, "font_serif_32");
    check_font(&font_body_14, "font_body_14");
    check_font(&font_body_16, "font_body_16");
    check_font(&font_h3, "font_h3");
    check_font(&font_micro, "font_micro");

    /* Register fonts */
    lv_xml_register_font(NULL, "font_serif_96", font_serif_96);
    lv_xml_register_font(NULL, "font_serif_64", font_serif_64);
    lv_xml_register_font(NULL, "font_serif_32", font_serif_32);
    lv_xml_register_font(NULL, "font_body_14", font_body_14);
    lv_xml_register_font(NULL, "font_body_16", font_body_16);
    lv_xml_register_font(NULL, "font_h3", font_h3);
    lv_xml_register_font(NULL, "font_micro", font_micro);

    /* Register subjects */
    lv_xml_register_subject(NULL, "subject_theme_dark", subject_theme_dark);
    lv_xml_register_subject(NULL, "subject_accent_idx", subject_accent_idx);
    lv_xml_register_subject(NULL, "subject_backlight", subject_backlight);
    lv_xml_register_subject(NULL, "subject_volume", subject_volume);
    lv_xml_register_subject(NULL, "subject_wifi_on", subject_wifi_on);
    lv_xml_register_subject(NULL, "subject_ble_on", subject_ble_on);
    lv_xml_register_subject(NULL, "subject_reduce_motion", subject_reduce_motion);
    lv_xml_register_subject(NULL, "subject_large_text", subject_large_text);
    lv_xml_register_subject(NULL, "subject_notes_dictating", subject_notes_dictating);
    lv_xml_register_subject(NULL, "subject_haptics_on", subject_haptics_on);
    lv_xml_register_subject(NULL, "subject_lock_wp", subject_lock_wp);
    lv_xml_register_subject(NULL, "subject_lock_clock_style", subject_lock_clock_style);
    lv_xml_register_subject(NULL, "subject_pomo_min", subject_pomo_min);
    lv_xml_register_subject(NULL, "subject_pomo_running", subject_pomo_running);
    lv_xml_register_subject(NULL, "subject_countdown_min", subject_countdown_min);
    lv_xml_register_subject(NULL, "subject_led_io4", subject_led_io4);
    lv_xml_register_subject(NULL, "subject_led_io7", subject_led_io7);
    lv_xml_register_subject(NULL, "subject_led_io12", subject_led_io12);
    lv_xml_register_subject(NULL, "subject_led_rgb", subject_led_rgb);
    lv_xml_register_subject(NULL, "subject_led_pwm", subject_led_pwm);
    lv_xml_register_subject(NULL, "subject_led_on", subject_led_on);
    lv_xml_register_subject(NULL, "subject_led_level", subject_led_level);
    lv_xml_register_subject(NULL, "subject_led_mode", subject_led_mode);
    lv_xml_register_subject(NULL, "subject_rf_filter", subject_rf_filter);
    lv_xml_register_subject(NULL, "subject_rf_name", subject_rf_name);
    lv_xml_register_subject(NULL, "subject_rf_rssi", subject_rf_rssi);
    lv_xml_register_subject(NULL, "subject_rf_mac", subject_rf_mac);
    lv_xml_register_subject(NULL, "subject_living_on", subject_living_on);
    lv_xml_register_subject(NULL, "subject_living_pct", subject_living_pct);
    lv_xml_register_subject(NULL, "subject_living_kelvin", subject_living_kelvin);
    lv_xml_register_subject(NULL, "subject_climate_temp10", subject_climate_temp10);
    lv_xml_register_subject(NULL, "subject_ai_skin", subject_ai_skin);
    lv_xml_register_subject(NULL, "subject_ai_talking", subject_ai_talking);
    lv_xml_register_subject(NULL, "subject_ai_reply", subject_ai_reply);
    lv_xml_register_subject(NULL, "subject_calc_expr", subject_calc_expr);
    lv_xml_register_subject(NULL, "subject_calc_display", subject_calc_display);
    lv_xml_register_subject(NULL, "subject_browser_state", subject_browser_state);
    lv_xml_register_subject(NULL, "subject_stand_mode", subject_stand_mode);
    lv_xml_register_subject(NULL, "subject_muted", subject_muted);
    lv_xml_register_subject(NULL, "subject_time_24h", subject_time_24h);
    lv_xml_register_subject(NULL, "subject_hh", subject_hh);
    lv_xml_register_subject(NULL, "subject_mm", subject_mm);
    lv_xml_register_subject(NULL, "subject_ampm", subject_ampm);
    lv_xml_register_subject(NULL, "subject_time_str", subject_time_str);
    lv_xml_register_subject(NULL, "subject_news_1", subject_news_1);
    lv_xml_register_subject(NULL, "subject_news_2", subject_news_2);
    lv_xml_register_subject(NULL, "subject_news_3", subject_news_3);
    lv_xml_register_subject(NULL, "subject_news_body", subject_news_body);
    lv_xml_register_subject(NULL, "subject_energy_w", subject_energy_w);
    lv_xml_register_subject(NULL, "subject_energy_kwh10", subject_energy_kwh10);
    lv_xml_register_subject(NULL, "subject_quote", subject_quote);
    lv_xml_register_subject(NULL, "subject_quote_author", subject_quote_author);
    lv_xml_register_subject(NULL, "subject_lock_photo_idx", subject_lock_photo_idx);
    lv_xml_register_subject(NULL, "subject_timer_remain", subject_timer_remain);
    lv_xml_register_subject(NULL, "subject_timer_total", subject_timer_total);
    lv_xml_register_subject(NULL, "subject_timer_custom_open", subject_timer_custom_open);
    lv_xml_register_subject(NULL, "subject_timer_h", subject_timer_h);
    lv_xml_register_subject(NULL, "subject_timer_m", subject_timer_m);
    lv_xml_register_subject(NULL, "subject_timer_s", subject_timer_s);
    lv_xml_register_subject(NULL, "subject_timer_label", subject_timer_label);
    lv_xml_register_subject(NULL, "subject_date_str", subject_date_str);

    /* Register callbacks */

    /* Register easing callbacks */
#endif

    /* Register all the global assets so that they won't be created again when globals.xml is parsed.
     * While running in the editor skip this step to update the preview when the XML changes */
#if defined(LV_USE_XML) && LV_USE_XML && !defined(LV_EDITOR_PREVIEW)
    /* Register images */
    lv_xml_register_image(NULL, "icon_back", icon_back);
    lv_xml_register_image(NULL, "icon_timer", icon_timer);
    lv_xml_register_image(NULL, "icon_calendar", icon_calendar);
    lv_xml_register_image(NULL, "icon_radar", icon_radar);
    lv_xml_register_image(NULL, "icon_cpu", icon_cpu);
    lv_xml_register_image(NULL, "icon_globe", icon_globe);
    lv_xml_register_image(NULL, "icon_brush", icon_brush);
    lv_xml_register_image(NULL, "icon_file_text", icon_file_text);
    lv_xml_register_image(NULL, "icon_calculator", icon_calculator);
    lv_xml_register_image(NULL, "icon_newspaper", icon_newspaper);
    lv_xml_register_image(NULL, "icon_lamp", icon_lamp);
    lv_xml_register_image(NULL, "icon_thermometer", icon_thermometer);
    lv_xml_register_image(NULL, "icon_zap", icon_zap);
    lv_xml_register_image(NULL, "icon_lock", icon_lock);
    lv_xml_register_image(NULL, "icon_settings", icon_settings);
    lv_xml_register_image(NULL, "icon_mic", icon_mic);
    lv_xml_register_image(NULL, "icon_sun", icon_sun);
    lv_xml_register_image(NULL, "photo_1", photo_1);
    lv_xml_register_image(NULL, "photo_2", photo_2);
    lv_xml_register_image(NULL, "photo_3", photo_3);
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
    /* Create all the permanent screens first so that they can reference each other */
    screen_ai_rabbit = lv_obj_create(NULL);
    screen_browser = lv_obj_create(NULL);
    screen_calc = lv_obj_create(NULL);
    screen_calendar = lv_obj_create(NULL);
    screen_climate = lv_obj_create(NULL);
    screen_confirm = lv_obj_create(NULL);
    screen_dimmer = lv_obj_create(NULL);
    screen_energy = lv_obj_create(NULL);
    screen_home = lv_obj_create(NULL);
    screen_home_2 = lv_obj_create(NULL);
    screen_lock = lv_obj_create(NULL);
    screen_news = lv_obj_create(NULL);
    screen_notes = lv_obj_create(NULL);
    screen_paint = lv_obj_create(NULL);
    screen_pcb_led = lv_obj_create(NULL);
    screen_quick = lv_obj_create(NULL);
    screen_radar = lv_obj_create(NULL);
    screen_settings = lv_obj_create(NULL);
    screen_stand = lv_obj_create(NULL);
    screen_timer = lv_obj_create(NULL);

    screen_ai_rabbit_create();
    screen_browser_create();
    screen_calc_create();
    screen_calendar_create();
    screen_climate_create();
    screen_confirm_create();
    screen_dimmer_create();
    screen_energy_create();
    screen_home_create();
    screen_home_2_create();
    screen_lock_create();
    screen_news_create();
    screen_notes_create();
    screen_paint_create();
    screen_pcb_led_create();
    screen_quick_create();
    screen_radar_create();
    screen_settings_create();
    screen_stand_create();
    screen_timer_create();
#endif
}

void tuya_home_os_set_target(uint32_t target)
{
    tuya_home_os_target = target;
}

uint32_t tuya_home_os_get_target(void)
{
    return tuya_home_os_target;
}

bool tuya_home_os_check_target(uint32_t target)
{
    return (tuya_home_os_target & target) ? true : false;
}

/* Callbacks */

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void check_font(lv_font_t ** font, const char * name)
{
    if (!(*font)) {
        *font = (lv_font_t *)LV_FONT_DEFAULT;
        LV_LOG_WARN("font `%s` was not set. Using `LV_FONT_DEFAULT` instead", name);
    }
}