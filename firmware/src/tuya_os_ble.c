/**
 * @file tuya_os_ble.c
 * @brief Non-intrusive NimBLE GAP observer listener for Tuya OS BLE RF Radar
 */

#include <stdio.h>
#include <string.h>

#include "ble_gap.h"
#include "tuya_os_ble.h"

static tuya_os_ble_dev_t             sg_devs[TUYA_OS_BLE_MAX_DEVS];
static uint32_t                      sg_dev_cnt  = 0;
static volatile int                  sg_scanning = 0;
static struct ble_gap_event_listener sg_listener;

static const char *__vendor_name(uint16_t mfg)
{
    switch (mfg) {
    case 0x004C: return "Apple";
    case 0x0006: return "Microsoft";
    case 0x0075: return "Samsung";
    case 0x00E0: return "Google";
    case 0x0059: return "Nordic";
    case 0x07D0: return "Tuya";
    case 0x0157: return "Huami";
    case 0x038F: return "Xiaomi";
    default:     return "";
    }
}

static void __parse_ad(const uint8_t *data, uint8_t len, char *name_out, size_t name_sz,
                       char *vendor_out, size_t vendor_sz)
{
    uint8_t pos = 0;
    while (pos < len) {
        uint8_t flen = data[pos++];
        if (flen == 0 || pos + flen > len) {
            break;
        }
        uint8_t        ftype = data[pos];
        const uint8_t *val   = data + pos + 1;
        uint8_t        vlen  = (uint8_t)(flen - 1);

        if ((ftype == 0x09u || (ftype == 0x08u && name_out[0] == '\0')) && vlen > 0) {
            size_t cp = (vlen < name_sz - 1) ? vlen : (name_sz - 1);
            for (size_t i = 0; i < cp; i++) {
                uint8_t ch  = val[i];
                name_out[i] = (ch >= 32 && ch <= 126) ? (char)ch : '?';
            }
            name_out[cp] = '\0';
        } else if (ftype == 0xFFu && vlen >= 2 && vendor_out[0] == '\0') {
            uint16_t    mfg = (uint16_t)val[0] | ((uint16_t)val[1] << 8);
            const char *vn  = __vendor_name(mfg);
            if (vn[0]) {
                snprintf(vendor_out, vendor_sz, "%s", vn);
            } else {
                snprintf(vendor_out, vendor_sz, "0x%04X", mfg);
            }
        }
        pos += flen;
    }
}

static int __gap_listener_cb(struct ble_gap_event *event, void *arg)
{
    (void)arg;
    if (!sg_scanning || !event || event->type != BLE_GAP_EVENT_DISC) {
        return 0;
    }

    int match = -1;
    for (uint32_t i = 0; i < sg_dev_cnt; i++) {
        if (memcmp(sg_devs[i].addr, event->disc.addr.val, 6) == 0) {
            match = (int)i;
            break;
        }
    }
    if (match < 0 && sg_dev_cnt < TUYA_OS_BLE_MAX_DEVS) {
        match = (int)sg_dev_cnt++;
        memset(&sg_devs[match], 0, sizeof(tuya_os_ble_dev_t));
        memcpy(sg_devs[match].addr, event->disc.addr.val, 6);
        sg_devs[match].addr_type = event->disc.addr.type;
        sg_devs[match].rssi      = event->disc.rssi;
    }
    if (match >= 0) {
        if (event->disc.rssi > sg_devs[match].rssi || sg_devs[match].rssi == 0) {
            sg_devs[match].rssi = event->disc.rssi;
        }
        __parse_ad(event->disc.data, event->disc.length_data,
                   sg_devs[match].name, sizeof(sg_devs[match].name),
                   sg_devs[match].vendor, sizeof(sg_devs[match].vendor));
    }
    return 0;
}

void tuya_os_ble_begin_collect(void)
{
    sg_scanning = 0;
    sg_dev_cnt  = 0;
    memset(sg_devs, 0, sizeof(sg_devs));
    ble_gap_event_listener_register(&sg_listener, __gap_listener_cb, NULL);
    sg_scanning = 1;
}

void tuya_os_ble_end_collect(void)
{
    sg_scanning = 0;
}

uint32_t tuya_os_ble_get_results(tuya_os_ble_dev_t *dst, uint32_t max_cnt)
{
    if (!dst || max_cnt == 0) {
        return 0;
    }
    uint32_t cnt = (sg_dev_cnt < max_cnt) ? sg_dev_cnt : max_cnt;
    memcpy(dst, sg_devs, cnt * sizeof(tuya_os_ble_dev_t));
    return cnt;
}
