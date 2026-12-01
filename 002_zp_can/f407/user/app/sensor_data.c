#include "sensor_data.h"
#include <errno.h>
#include <stddef.h>
#include <zephyr/kernel.h>

K_MUTEX_DEFINE(sensor_mutex);

static sensor_data_t sensor_data = {0};

int sensor_data_set_accel(float x, float y, float z)
{
    int ret = k_mutex_lock(&sensor_mutex, K_FOREVER);

    if(ret < 0){
        return ret;
    }

    sensor_data.x = x;
    sensor_data.y = y;
    sensor_data.z = z;

    return k_mutex_unlock(&sensor_mutex);
}

int sensor_data_set_distance(float distance)
{
    int ret = k_mutex_lock(&sensor_mutex, K_FOREVER);

    if(ret < 0){
        return ret;
    }

    sensor_data.distance = distance;

    return k_mutex_unlock(&sensor_mutex);
}

int sensor_data_get(sensor_data_t *data)
{
    if (data == NULL){
        return -EINVAL;
    }

    int ret = k_mutex_lock(&sensor_mutex, K_FOREVER);

    if(ret < 0){
        return ret;
    }

    *data = sensor_data;

    return k_mutex_unlock(&sensor_mutex);
}