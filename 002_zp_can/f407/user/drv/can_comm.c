#include "can_comm.h"
#include "can_app_config.h"

#include <errno.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>

#define CAN_NODE DT_CHOSEN(zephyr_canbus)

static const struct device *const can_dev = DEVICE_DT_GET(CAN_NODE);

CAN_MSGQ_DEFINE(can_rx_queue, CAN_RX_QUEUE_SIZE);

int can_comm_init(void)
{
	int ret;
	int filter_id;

	const struct can_filter filter = {
		.id = CAN_RX_FILTER_ID,
		.mask = CAN_RX_FILTER_MASK,
		.flags = 0
	};

	if (!device_is_ready(can_dev)) {
		return -ENODEV;
	}

	ret = can_set_mode(can_dev, CAN_MODE_NORMAL);

	if (ret < 0) {
		return ret;
	}

	filter_id = can_add_rx_filter_msgq(can_dev, &can_rx_queue, &filter);

	if (filter_id < 0) {
		return filter_id;
	}

	ret = can_start(can_dev);

	if (ret < 0) {
		can_remove_rx_filter(can_dev, filter_id);
		return ret;
	}

	return 0;
}

int can_comm_send(uint16_t id, const uint8_t *data, uint8_t dlc)
{
	if (data == NULL || dlc > 8 || id > CAN_STD_ID_MASK) {
		return -EINVAL;
	}

	struct can_frame frame = {
		.id = id,
		.dlc = dlc,
		.flags = 0
	};

	memcpy(frame.data, data, dlc);

	return can_send(can_dev, &frame, K_MSEC(CAN_TX_TIMEOUT_MS), NULL, NULL);
}

int can_comm_receive(struct can_frame *frame)
{
	if (frame == NULL) {
		return -EINVAL;
	}

	return k_msgq_get(&can_rx_queue, frame, K_FOREVER);
}