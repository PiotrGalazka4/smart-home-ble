#ifndef OBSERVER_H_
#define OBSERVER_H_

#include <zephyr/net_buf.h>

typedef int (*sensor_data_received_cb_t)(const char *sensor_id, struct net_buf_simple *buf);

struct sensor_observer_cb {
    sensor_data_received_cb_t sensor_data_received;
};

int sensor_observer_init(struct sensor_observer_cb *callbacks);
int sensor_observer_start(void);

#endif /* OBSERVER_H_ */