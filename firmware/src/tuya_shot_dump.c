#include "lvgl.h"
#include "tal_uart.h"
#include "tal_log.h"

#include <string.h>

extern lv_obj_t * screen_home;
extern lv_obj_t * screen_home_2;
extern lv_obj_t * screen_lock;
extern lv_obj_t * screen_quick;
extern lv_obj_t * screen_browser;
extern lv_obj_t * screen_timer;
extern lv_obj_t * screen_calendar;
extern lv_obj_t * screen_radar;
extern lv_obj_t * screen_pcb_led;
extern lv_obj_t * screen_ai_rabbit;
extern lv_obj_t * screen_dimmer;
extern lv_obj_t * screen_climate;
extern lv_obj_t * screen_calc;
extern lv_obj_t * screen_notes;
extern lv_obj_t * screen_settings;
extern lv_obj_t * screen_paint;
extern lv_obj_t * screen_news;
extern lv_obj_t * screen_energy;
extern lv_obj_t * screen_stand;

static void __uart_send(const uint8_t * data, uint32_t len)
{
    uint32_t sent = 0;
    while (sent < len) {
        uint32_t chunk = len - sent;
        if (chunk > 4096) {
            chunk = 4096;
        }
        int written = tal_uart_write(TUYA_UART_NUM_0, data + sent, chunk);
        if (written <= 0) {
            return;
        }
        sent += (uint32_t)written;
    }
}

static void __dump_one(const char * name, lv_obj_t * scr)
{
    if (scr == NULL) {
        return;
    }
    lv_screen_load(scr);
    lv_refr_now(NULL);
    lv_timer_handler();

    lv_draw_buf_t * snap = lv_snapshot_take(scr, LV_COLOR_FORMAT_RGB565);
    if (snap == NULL) {
        return;
    }

    char header[64];
    int header_len = snprintf(header, sizeof(header), "\n@@SHOT %s %u %u %u\n",
                              name, (unsigned)snap->header.w, (unsigned)snap->header.h,
                              (unsigned)snap->data_size);
    __uart_send((const uint8_t *)header, (uint32_t)header_len);
    __uart_send(snap->data, snap->data_size);

    lv_draw_buf_destroy(snap);
}

void tuya_shot_dump_all(void)
{
    PR_NOTICE("tuya_shot: dumping screens over UART");

    __dump_one("home", screen_home);
    __dump_one("home_2", screen_home_2);
    __dump_one("lock", screen_lock);
    __dump_one("quick", screen_quick);
    __dump_one("browser", screen_browser);
    __dump_one("timer", screen_timer);
    __dump_one("calendar", screen_calendar);
    __dump_one("radar", screen_radar);
    __dump_one("led", screen_pcb_led);
    __dump_one("ai", screen_ai_rabbit);
    __dump_one("dimmer", screen_dimmer);
    __dump_one("climate", screen_climate);
    __dump_one("calc", screen_calc);
    __dump_one("notes", screen_notes);
    __dump_one("settings", screen_settings);
    __dump_one("paint", screen_paint);
    __dump_one("news", screen_news);
    __dump_one("energy", screen_energy);
    __dump_one("stand", screen_stand);

    lv_screen_load(screen_home);
    PR_NOTICE("tuya_shot: done");
}
