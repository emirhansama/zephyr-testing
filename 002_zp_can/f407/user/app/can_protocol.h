#ifndef CAN_PROTOCOL_H
#define CAN_PROTOCOL_H

#include <stdint.h>
#include "sensor_data.h"

int can_protocol_pack(uint16_t id, const sensor_data_t *sensor, uint8_t *data, uint8_t *dlc);

#endif