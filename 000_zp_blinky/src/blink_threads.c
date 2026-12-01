#include "blink_threads.h"
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define LED1_NODE DT_ALIAS(led0)
#define LED2_NODE DT_ALIAS(led1)
#define LED3_NODE DT_ALIAS(led2)

static const struct gpio_dt_spec led1 = GPIO_DT_SPEC_GET(LED1_NODE, gpios);


void led1_thread(void *p1, void *pr, void *p3)
{
    if(!gpio_is_ready_dt(&led1)) {
        return;
    }

    if(gpio_pin_configure_dt(&led1, GPIO_OUTPUT_INACTIVE) < 0){
        return;
    }

    while(1){
        gpio_pin_toggle_dt(&led1);
        k_msleep(200);
    }
}

static const struct gpio_dt_spec led2 = GPIO_DT_SPEC_GET(LED2_NODE, gpios);


void led2_thread(void *p1, void *pr, void *p3)
{
    if(!gpio_is_ready_dt(&led2)) {
        return;
    }

    if(gpio_pin_configure_dt(&led2, GPIO_OUTPUT_INACTIVE) < 0){
        return;
    }

    while(1){
        gpio_pin_toggle_dt(&led2);
        k_msleep(400);
    }
}

static const struct gpio_dt_spec led3 = GPIO_DT_SPEC_GET(LED3_NODE, gpios);


void led3_thread(void *p1, void *pr, void *p3)
{
    if(!gpio_is_ready_dt(&led3)) {
        return;
    }

    if(gpio_pin_configure_dt(&led3, GPIO_OUTPUT_INACTIVE) < 0){
        return;
    }

    while(1){
        gpio_pin_toggle_dt(&led3);
        k_msleep(600);
    }
}