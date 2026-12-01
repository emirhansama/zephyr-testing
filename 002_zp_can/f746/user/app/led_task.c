#include "led_task.h"
#include "can_app_config.h"

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

#define BLUE_LED_NODE                                   DT_NODELABEL(blue_led)

static const struct gpio_dt_spec blue_led = GPIO_DT_SPEC_GET(BLUE_LED_NODE, gpios);

void led_task(void *arg1, void *arg2, void *arg3)
{
	(void)arg1;
	(void)arg2;
	(void)arg3;

	int ret;

	if (!gpio_is_ready_dt(&blue_led)) {
		return;
	}

	ret = gpio_pin_configure_dt(&blue_led, GPIO_OUTPUT_INACTIVE);

	if (ret < 0) {
		return;
	}

	while (1) {
		gpio_pin_toggle_dt(&blue_led);
		k_msleep(LED_TASK_PERIOD_MS);
	}
}