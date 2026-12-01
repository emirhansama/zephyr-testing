#include "can_protocol.h"
#include "can_app_config.h"

#include <errno.h>
#include <string.h>
#include <zephyr/sys/byteorder.h>

int can_protocol_pack(uint16_t id, const sensor_data_t *sensor, uint8_t *data, uint8_t *dlc)
{
	float value;
	int16_t x;
	int16_t y;
	int16_t z;
	uint16_t distance;

	if (sensor == NULL || data == NULL || dlc == NULL) {
		return -EINVAL;
	}

	switch (id) {
	case CAN_ID_ACCEL_X:
		value = sensor->x;
		break;

	case CAN_ID_ACCEL_Y:
		value = sensor->y;
		break;

	case CAN_ID_ACCEL_Z:
		value = sensor->z;
		break;

	case CAN_ID_DISTANCE:
		value = sensor->distance;
		break;

	case CAN_ID_ALL:
		x = (int16_t)(sensor->x * 1000.0f);
		y = (int16_t)(sensor->y * 1000.0f);
		z = (int16_t)(sensor->z * 1000.0f);
		distance = (uint16_t)(sensor->distance * 10.0f);

		sys_put_le16((uint16_t)x, &data[0]);
		sys_put_le16((uint16_t)y, &data[2]);
		sys_put_le16((uint16_t)z, &data[4]);
		sys_put_le16(distance, &data[6]);

		*dlc = CAN_DLC_ALL;

		return 0;

	default:
		return -EINVAL;
	}

	memcpy(data, &value, sizeof(float));

	*dlc = CAN_DLC_FLOAT;

	return 0;
}