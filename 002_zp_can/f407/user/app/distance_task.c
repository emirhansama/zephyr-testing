#include "distance_task.h"
#include "can_app_config.h"
#include "sensor_data.h"

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/sensor.h>

#define HCSR04_NODE                 DT_ALIAS(distance_sensor)

static const struct device *const hcsr04 = DEVICE_DT_GET(HCSR04_NODE);

void distance_task(void *arg1, void *arg2, void *arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;

    struct sensor_value distance;
    int ret;

    if(!device_is_ready(hcsr04)) {
        return;
    }

    int64_t next_tick = k_uptime_get();

    while(1) {
        ret = sensor_sample_fetch(hcsr04);

        if(ret == 0) {
            ret = sensor_channel_get(hcsr04, SENSOR_CHAN_DISTANCE, &distance);
            if(ret == 0) {
                float distance_cm = sensor_value_to_float(&distance) * 100.0f;

                ret = sensor_data_set_distance(distance_cm);
            }
        }

        next_tick += DIST_TASK_PERIOD_MS;
        k_sleep(K_TIMEOUT_ABS_MS(next_tick));
    }
}