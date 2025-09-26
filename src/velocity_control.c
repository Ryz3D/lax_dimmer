#include "velocity_control.h"

#include <math.h>

void velocity_control_init(velocity_control_t *vc, int32_t init_value) {
    vc->velocity = 0;
    vc->value_f = fmin(1, fmax(0, ((double)init_value - vc->value_min) / (vc->value_max - vc->value_min)));
}

void velocity_control_update(velocity_control_t *vc, double input) {
    if (fabs(input) < 0.05) {
        vc->velocity *= (1.0 - vc->lerp_factor_zero);
    } else {
        vc->velocity = (1.0 - vc->lerp_factor) * vc->velocity + vc->lerp_factor * input;
    }
    vc->value_f += vc->velocity * vc->max_velocity;
    if (vc->value_f <= 0) {
        vc->value_f = 0;
        vc->velocity = 0;
    } else if (vc->value_f >= 1) {
        vc->value_f = 1;
        vc->velocity = 0;
    }
    vc->value_i = (int32_t)round(vc->value_f * (vc->value_max - vc->value_min) + vc->value_min);
}
