#include <zephyr/types.h>
#include <stddef.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/kernel.h>

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/uuid.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/logging/log.h>

#include "sensor_observer.h"

LOG_MODULE_REGISTER(sensor_observer, LOG_LEVEL_INF);

static struct sensor_observer_cb observer_callbacks;

static void scan_cb(const bt_addr_le_t *addr, int8_t rssi, uint8_t adv_type,
                struct net_buf_simple *buf)
{
    int err = observer_callbacks.sensor_data_received(bt_addr_le_str(addr), buf);
    if(err) {
        LOG_ERR("Error in sensor data received callback: %d", err);
    }
}

static struct bt_le_scan_param scan_param = {
    .type     = BT_LE_SCAN_TYPE_PASSIVE,
    .options  = BT_LE_SCAN_OPT_NONE,
    .interval = BT_GAP_SCAN_FAST_INTERVAL,
    .window   = BT_GAP_SCAN_FAST_WINDOW,
};

int sensor_observer_start(void)
{
    int err = bt_le_scan_start(&scan_param, scan_cb);
    if (err) {
        LOG_ERR("Failed to start scan: %d", err);
        return err;
    }
    return 0;
}

int sensor_observer_init(struct sensor_observer_cb *callbacks)
{
    if(callbacks){
        observer_callbacks.sensor_data_received = callbacks->sensor_data_received;
        return 0;
    }
    LOG_ERR("Sensor observer callbacks not set");
    return -1;
}