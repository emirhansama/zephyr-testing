#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H

typedef struct {
    float x;
    float y;
    float z;
    float distance;
} sensor_data_t;

int sensor_data_set_accel(float x, float y, float z);
int sensor_data_set_distance(float distance);
int sensor_data_get(sensor_data_t *data);

#endif