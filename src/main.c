#include <math.h>

#include "sdkconfig.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "charge_pump_pwm.h"
#include "led_pwm.h"
#include "poti_adc.h"
#include "velocity_control.h"

#define min(a, b) ((a) <= (b) ? (a) : (b))
#define max(a, b) ((a) >= (b) ? (a) : (b))

static const char *TAG = "main";

velocity_control_t vc_brightness = {
    .lerp_factor = 0.025, .lerp_factor_zero = 0.03,
    .max_velocity = 0.005,
    .value_min = 0, .value_max = ((1 << 12) - 1),
};

velocity_control_t vc_temperature = {
    .lerp_factor = 0.025, .lerp_factor_zero = 0.03,
    .max_velocity = 0.005,
    .value_min = 0, .value_max = 900,
};

static void loop();

void app_main() {
    charge_pump_pwm_init();
    led_pwm_init();
    poti_adc_init();

    ESP_LOGI(TAG, "alive");

    velocity_control_init(&vc_brightness, 0);
    velocity_control_init(&vc_temperature, 900);

    vc_brightness.velocity = 1.75;
    vc_temperature.velocity = -1.45;

    while (1) {
        loop();
    }
}

static void loop() {
    velocity_control_update(&vc_brightness, poti_adc_get_y());
    velocity_control_update(&vc_temperature, poti_adc_get_x());

    double color_vector_alpha = (double)vc_temperature.value_i / 10.0 * M_PI / 180.0;
    led_pwm_set_c((uint16_t)min(((1 << 12) - 1), max(0, (double)vc_brightness.value_i * cos(color_vector_alpha))));
    led_pwm_set_w((uint16_t)min(((1 << 12) - 1), max(0, (double)vc_brightness.value_i * sin(color_vector_alpha))));

    ESP_LOGI(TAG, "%.1lf%% %.1lf°",
        100.0 * (double)vc_brightness.value_i / vc_brightness.value_max,
        (double)vc_temperature.value_i / 10.0);

    vTaskDelay(pdMS_TO_TICKS(10));
}
