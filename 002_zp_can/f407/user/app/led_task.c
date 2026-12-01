#include "led_task.h"
#include "can_app_config.h"
#include "sensor_data.h"
#include "pwm_leds.h"

#include <stdint.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define BLUE_LED_NODE                         DT_ALIAS(blue_led)

static const struct gpio_dt_spec blue_led = GPIO_DT_SPEC_GET(BLUE_LED_NODE, gpios);


static void led_blink_callback(struct k_timer *timer)
{
    (void)timer;

    gpio_pin_toggle_dt(&blue_led);
}

K_TIMER_DEFINE(blink_timer, led_blink_callback, NULL);


static uint8_t accel_to_duty(float acceleration)
{
    if (acceleration <= 0.0f) {
        return 0;
    }

    if (acceleration >= LED_MAX_ACCEL_G) {
        return MAX_DUTY_PERCENT;
    }

    return (uint8_t)((acceleration / LED_MAX_ACCEL_G) * MAX_DUTY_PERCENT);
}


void led_task(void *arg1, void *arg2, void *arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;

    sensor_data_t data;
    int ret;
    int32_t blink_period = BLINK_SLOW_MS;

    if (!gpio_is_ready_dt(&blue_led)) {
        return;
    }

    ret = gpio_pin_configure_dt(&blue_led, GPIO_OUTPUT_INACTIVE);

    if (ret < 0) {
        return;
    }

    ret = pwm_leds_init();

    if (ret < 0) {
        return;
    }

    k_timer_start(&blink_timer, K_MSEC(blink_period), K_MSEC(blink_period));

    while (1) {
        ret = sensor_data_get(&data);

        if (ret == 0) {
            uint8_t green_duty = accel_to_duty(data.x);
            uint8_t orange_duty = accel_to_duty(data.y);
            uint8_t red_duty = accel_to_duty(data.z);

            ret = pwm_leds_set_duty(green_duty, orange_duty, red_duty);

            int32_t new_period = BLINK_SLOW_MS;

            if (data.distance > 0.0f && data.distance < DIST_NEAR_CM) {
                new_period = BLINK_FAST_MS;
            } else if (data.distance > 0.0f && data.distance < DIST_FAR_CM) {
                new_period = BLINK_MEDIUM_MS;
            }

            if (new_period != blink_period) {
                blink_period = new_period;
                k_timer_start(&blink_timer, K_MSEC(blink_period), K_MSEC(blink_period));
            }
        }

        k_msleep(LED_TASK_PERIOD_MS);
    }
}