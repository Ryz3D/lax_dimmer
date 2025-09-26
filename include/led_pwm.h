#pragma once

#include <stdint.h>

void led_pwm_init();
void led_pwm_set_c(uint16_t duty);
void led_pwm_set_w(uint16_t duty);
