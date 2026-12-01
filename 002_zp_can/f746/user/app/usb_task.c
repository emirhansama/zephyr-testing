#include "usb_task.h"
#include "usb_comm.h"
#include "can_protocol.h"
#include "can_app_config.h"

#include <stdbool.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

static void usb_print_help(void)
{
	usb_comm_send("\r\n0: Help\r\n");
	usb_comm_send("1: Accel X\r\n");
	usb_comm_send("2: Accel Y\r\n");
	usb_comm_send("3: Accel Z\r\n");
	usb_comm_send("4: Distance\r\n");
	usb_comm_send("5: All sensors\r\n");
	usb_comm_send("6: Toggle continuous mode\r\n");
}

static void usb_print_response(const can_response_t *response)
{
	char buffer[USB_TX_BUFFER_SIZE];

	if (response->status < 0) {
		snprintk(buffer, sizeof(buffer), "CAN error: %d\r\n", response->status);
		usb_comm_send(buffer);
		return;
	}

	switch (response->id) {
	case CAN_ID_ACCEL_X:
		snprintk(buffer, sizeof(buffer), "X: %.3f g\r\n", (double)response->sensor.x);
		break;

	case CAN_ID_ACCEL_Y:
		snprintk(buffer, sizeof(buffer), "Y: %.3f g\r\n", (double)response->sensor.y);
		break;

	case CAN_ID_ACCEL_Z:
		snprintk(buffer, sizeof(buffer), "Z: %.3f g\r\n", (double)response->sensor.z);
		break;

	case CAN_ID_DISTANCE:
		snprintk(buffer, sizeof(buffer), "Distance: %.1f cm\r\n", (double)response->sensor.distance);
		break;

	case CAN_ID_ALL:
		snprintk(buffer, sizeof(buffer), "X: %.3f g | Y: %.3f g | Z: %.3f g | Distance: %.1f cm\r\n", (double)response->sensor.x, (double)response->sensor.y, (double)response->sensor.z, (double)response->sensor.distance);
		break;

	default:
		return;
	}

	usb_comm_send(buffer);
}

void usb_task(void *arg1, void *arg2, void *arg3)
{
	(void)arg1;
	(void)arg2;
	(void)arg3;

	uint8_t command;
	uint16_t id;
	int ret;
	int64_t last_request = 0;
	bool continuous = false;

	can_response_t response;

	while (usb_comm_init() < 0) {
		k_msleep(1000);
	}

	while (1) {
		if (usb_comm_receive(&command) == 0) {
			switch (command) {
			case '0':
				usb_print_help();
				break;

			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
				id = CAN_ID_ACCEL_X + (command - '1');
				ret = can_protocol_put_request(id);

				if (ret < 0) {
					usb_comm_send("Request queue full\r\n");
				}
				break;

			case '6':
				continuous = !continuous;
				last_request = k_uptime_get();

				if (continuous) {
					usb_comm_send("Continuous mode ON\r\n");
				} else {
					usb_comm_send("Continuous mode OFF\r\n");
				}
				break;

			case '\r':
			case '\n':
				break;

			default:
				usb_comm_send("Invalid command\r\n");
				break;
			}
		}

		if (continuous && k_uptime_get() - last_request >= CAN_CONTINUOUS_PERIOD_MS) {
			ret = can_protocol_put_request(CAN_ID_ALL);

			if (ret < 0) {
				usb_comm_send("Request queue full\r\n");
			}

			last_request = k_uptime_get();
		}

		while (can_protocol_get_response(&response) == 0) {
			usb_print_response(&response);
		}

		k_msleep(USB_TASK_PERIOD_MS);
	}
}