#ifndef PWM_LEDS_H
#define PWM_LEDS_H

#include <stdint.h>

int pwm_leds_init(void);

int pwm_leds_set_duty(uint8_t green_percent, uint8_t orange_percent, uint8_t red_percent);

#endif