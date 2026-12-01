#include "pwm_leds.h"

#include <errno.h>
#include <zephyr/drivers/pwm.h>

#define GREEN_LED_NODE                          DT_NODELABEL(green_pwm_led)
#define ORANGE_LED_NODE                         DT_NODELABEL(orange_pwm_led)
#define RED_LED_NODE                            DT_NODELABEL(red_pwm_led)

#define MAX_DUTY_PERCENT                        (100)

static const struct pwm_dt_spec green_led = PWM_DT_SPEC_GET(GREEN_LED_NODE);
static const struct pwm_dt_spec orange_led = PWM_DT_SPEC_GET(ORANGE_LED_NODE);
static const struct pwm_dt_spec red_led = PWM_DT_SPEC_GET(RED_LED_NODE);

int pwm_leds_init(void)
{
    if (!pwm_is_ready_dt(&green_led) ||
        !pwm_is_ready_dt(&orange_led) ||
        !pwm_is_ready_dt(&red_led)) {
        return -ENODEV;
    }

    return pwm_leds_set_duty(0, 0, 0);
}

int pwm_leds_set_duty(uint8_t green_percent, uint8_t orange_percent, uint8_t red_percent)
{
    if (green_percent > MAX_DUTY_PERCENT || orange_percent > MAX_DUTY_PERCENT || red_percent > MAX_DUTY_PERCENT) {
        return -EINVAL;
    }

    int ret;

    ret = pwm_set_pulse_dt(&green_led, green_led.period * green_percent / 100);

    if (ret < 0) {
        return ret;
    }

    ret = pwm_set_pulse_dt(&orange_led, orange_led.period * orange_percent / 100);

    if (ret < 0) {
        return ret;
    }

    ret = pwm_set_pulse_dt(&red_led, red_led.period * red_percent / 100);

    if (ret < 0) {
        return ret;
    }

    return 0;
}