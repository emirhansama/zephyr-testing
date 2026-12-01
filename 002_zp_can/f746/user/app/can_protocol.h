#ifndef CAN_PROTOCOL_H
#define CAN_PROTOCOL_H

#include <stdint.h>

typedef struct {
	float x;
	float y;
	float z;
	float distance;
} sensor_data_t;

typedef struct {
	uint16_t id;
	sensor_data_t sensor;
	int status;
} can_response_t;

int can_protocol_unpack(uint16_t id, const uint8_t *data, uint8_t dlc, sensor_data_t *sensor);

int can_protocol_put_request(uint16_t id);
int can_protocol_get_request(uint16_t *id);

int can_protocol_put_response(const can_response_t *response);
int can_protocol_get_response(can_response_t *response);

#endif