#include "can_protocol.h"
#include "can_app_config.h"

#include <errno.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/byteorder.h>

K_MSGQ_DEFINE(can_request_queue, sizeof(uint16_t), CAN_REQUEST_QUEUE_SIZE, 4);
K_MSGQ_DEFINE(can_response_queue, sizeof(can_response_t), CAN_RESPONSE_QUEUE_SIZE, 4);

int can_protocol_unpack(uint16_t id, const uint8_t *data, uint8_t dlc, sensor_data_t *sensor)
{
	float value;
	int16_t x;
	int16_t y;
	int16_t z;
	uint16_t distance;

	if (data == NULL || sensor == NULL) {
		return -EINVAL;
	}

	if (id == CAN_ID_ALL) {
		if (dlc != CAN_DLC_ALL) {
			return -EINVAL;
		}

		x = (int16_t)sys_get_le16(&data[0]);
		y = (int16_t)sys_get_le16(&data[2]);
		z = (int16_t)sys_get_le16(&data[4]);
		distance = sys_get_le16(&data[6]);

		sensor->x = (float)x / 1000.0f;
		sensor->y = (float)y / 1000.0f;
		sensor->z = (float)z / 1000.0f;
		sensor->distance = (float)distance / 10.0f;

		return 0;
	}

	if (dlc != CAN_DLC_FLOAT) {
		return -EINVAL;
	}

	memcpy(&value, data, sizeof(float));

	switch (id) {
	case CAN_ID_ACCEL_X:
		sensor->x = value;
		break;

	case CAN_ID_ACCEL_Y:
		sensor->y = value;
		break;

	case CAN_ID_ACCEL_Z:
		sensor->z = value;
		break;

	case CAN_ID_DISTANCE:
		sensor->distance = value;
		break;

	default:
		return -EINVAL;
	}

	return 0;
}

int can_protocol_put_request(uint16_t id)
{
	if (id < CAN_ID_ACCEL_X || id > CAN_ID_ALL) {
		return -EINVAL;
	}

	return k_msgq_put(&can_request_queue, &id, K_NO_WAIT);
}

int can_protocol_get_request(uint16_t *id)
{
	if (id == NULL) {
		return -EINVAL;
	}

	return k_msgq_get(&can_request_queue, id, K_FOREVER);
}

int can_protocol_put_response(const can_response_t *response)
{
	if (response == NULL) {
		return -EINVAL;
	}

	return k_msgq_put(&can_response_queue, response, K_NO_WAIT);
}

int can_protocol_get_response(can_response_t *response)
{
	if (response == NULL) {
		return -EINVAL;
	}

	return k_msgq_get(&can_response_queue, response, K_NO_WAIT);
}