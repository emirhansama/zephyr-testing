#include "can_task.h"
#include "can_comm.h"
#include "can_protocol.h"
#include "sensor_data.h"

#include <zephyr/kernel.h>

void can_task(void *arg1, void *arg2, void *arg3)
{
	(void)arg1;
	(void)arg2;
	(void)arg3;

	struct can_frame frame;
	sensor_data_t sensor;
	uint8_t data[8];
	uint8_t dlc;
	int ret;

	while (can_comm_init() < 0) {
		k_msleep(1000);
	}

	while (1) {
		ret = can_comm_receive(&frame);

		if (ret < 0) {
			continue;
		}

		if (!(frame.flags & CAN_FRAME_RTR)) {
			continue;
		}

		ret = sensor_data_get(&sensor);

		if (ret < 0) {
			continue;
		}

		ret = can_protocol_pack(frame.id, &sensor, data, &dlc);

		if (ret < 0) {
			continue;
		}

		ret = can_comm_send(frame.id, data, dlc);

		if (ret < 0) {
			continue;
		}
	}
}