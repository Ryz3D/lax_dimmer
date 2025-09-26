#pragma once

#include <stdint.h>

typedef struct velocity_control {
    double lerp_factor, lerp_factor_zero; // public config
    double max_velocity; // public config
    int32_t value_min, value_max; // public config
    int32_t value_i; // public output

    double velocity; // private
    double value_f; // private
} velocity_control_t;

void velocity_control_init(velocity_control_t *vc, int32_t init_value);
void velocity_control_update(velocity_control_t *vc, double input);
