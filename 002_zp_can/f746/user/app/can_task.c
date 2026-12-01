#include "can_task.h"
#include "can_comm.h"
#include "can_protocol.h"
#include "can_app_config.h"

#include <errno.h>
#include <zephyr/kernel.h>

void can_task(void *arg1, void *arg2, void *arg3)
{
	(void)arg1;
	(void)arg2;
	(void)arg3;

	uint16_t id;
	uint8_t dlc;
	int ret;

	struct can_frame frame;
	can_response_t response;

	while (can_comm_init() < 0) {
		k_msleep(1000);
	}

	while (1) {
		ret = can_protocol_get_request(&id);

		if (ret < 0) {
			continue;
		}

		response = (can_response_t){0};
		response.id = id;

		if (id == CAN_ID_ALL) {
			dlc = CAN_DLC_ALL;
		} else {
			dlc = CAN_DLC_FLOAT;
		}

		ret = can_comm_send_request(id, dlc);

		if (ret == 0) {
			ret = can_comm_receive(&frame);
		}

		if (ret == 0) {
			if (frame.id != id || (frame.flags & CAN_FRAME_RTR)) {
				ret = -EIO;
			} else {
				ret = can_protocol_unpack(frame.id, frame.data, frame.dlc, &response.sensor);
			}
		}

		response.status = ret;

		can_protocol_put_response(&response);
	}
}