/**
 * @file tuya_os_ble.h
 * @brief Lightweight NimBLE observer advertisement collector for Tuya OS RF Radar
 */

#ifndef __TUYA_OS_BLE_H__
#define __TUYA_OS_BLE_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TUYA_OS_BLE_MAX_DEVS 16

typedef struct {
    uint8_t addr[6];
    uint8_t addr_type;
    int8_t  rssi;
    char    name[32];
    char    vendor[20];
} tuya_os_ble_dev_t;

/**
 * @brief Register the NimBLE GAP observer listener and clear previous scan results.
 */
void tuya_os_ble_begin_collect(void);

/**
 * @brief Stop accepting BLE advertisement reports for the current scan window.
 */
void tuya_os_ble_end_collect(void);

/**
 * @brief Copy collected BLE devices into dst (up to max_cnt). Returns count copied.
 */
uint32_t tuya_os_ble_get_results(tuya_os_ble_dev_t *dst, uint32_t max_cnt);

#ifdef __cplusplus
}
#endif

#endif /* __TUYA_OS_BLE_H__ */
