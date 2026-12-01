#include "usb_comm.h"
#include "can_app_config.h"

#include <errno.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>

#define USB_NODE DT_NODELABEL(usb_cdc)

static const struct device *const usb_dev = DEVICE_DT_GET(USB_NODE);

K_MSGQ_DEFINE(usb_rx_queue, sizeof(uint8_t), USB_RX_QUEUE_SIZE, 1);

static void usb_rx_callback(const struct device *dev, void *user_data)
{
	(void)user_data;

	uint8_t data;

	uart_irq_update(dev);

	if (uart_irq_rx_ready(dev) <= 0) {
		return;
	}

	while (uart_fifo_read(dev, &data, 1) == 1) {
		k_msgq_put(&usb_rx_queue, &data, K_NO_WAIT);
	}
}

int usb_comm_init(void)
{
	int ret;

	if (!device_is_ready(usb_dev)) {
		return -ENODEV;
	}

	ret = uart_irq_callback_user_data_set(usb_dev, usb_rx_callback, NULL);

	if (ret < 0) {
		return ret;
	}

	uart_irq_rx_enable(usb_dev);

	return 0;
}

int usb_comm_send(const char *text)
{
	uint32_t dtr;
	int ret;

	if (text == NULL) {
		return -EINVAL;
	}

	ret = uart_line_ctrl_get(usb_dev, UART_LINE_CTRL_DTR, &dtr);

	if (ret < 0) {
		return ret;
	}

	if (!dtr) {
		return -ENOTCONN;
	}

	while (*text != '\0') {
		uart_poll_out(usb_dev, *text);
		text++;
	}

	return 0;
}

int usb_comm_receive(uint8_t *data)
{
	if (data == NULL) {
		return -EINVAL;
	}

	return k_msgq_get(&usb_rx_queue, data, K_NO_WAIT);
}