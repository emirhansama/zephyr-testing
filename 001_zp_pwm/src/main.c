#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "lis3dsh.h"
#include "pwm_leds.h"

#define SENSOR_READ_INTERVAL_MS                 (20)
#define MAX_ACCEL_G                             (1.0f)
#define MAX_DUTY_PERCENT                        (100)


static uint8_t accel_to_duty(float acceleration)
{
    if (acceleration <= 0.0f) {
        return 0;
    }

    if (acceleration >= MAX_ACCEL_G) {
        return MAX_DUTY_PERCENT;
    }

    return (uint8_t)((acceleration / MAX_ACCEL_G) * MAX_DUTY_PERCENT);
}


int main(void)
{
    int ret;

    ret = pwm_leds_init();

    if (ret < 0) {
        printk("PWM initialization failed: %d\n", ret);
        return ret;
    }

    ret = lis3dsh_init();

    if (ret < 0) {
        printk("LIS3DSH initialization failed: %d\n", ret);
        return ret;
    }

    float x, y, z;

    while (1) {

        ret = lis3dsh_read_xyz(&x, &y, &z);

        if (ret < 0) {
            printk("LIS3DSH read failed: %d\n", ret);
            k_msleep(SENSOR_READ_INTERVAL_MS);
            continue;
        }

        uint8_t green_duty = accel_to_duty(x);
        uint8_t orange_duty = accel_to_duty(y);
        uint8_t red_duty = accel_to_duty(z);

        ret = pwm_leds_set_duty(green_duty,
                               orange_duty,
                               red_duty);

        if (ret < 0) {
            printk("PWM update failed: %d\n", ret);
        }

        k_msleep(SENSOR_READ_INTERVAL_MS);
    }

    return 0;
}