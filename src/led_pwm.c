#include "led_pwm.h"

#include "driver/gpio.h"
#include "driver/ledc.h"

#define PWM_FREQUENCY 10000
#define TIMER_UNIT LEDC_TIMER_0
#define TIMER_CHANNEL_C LEDC_CHANNEL_0
#define TIMER_CHANNEL_W LEDC_CHANNEL_1
// onboard led
// #define GPIO_LED_C GPIO_NUM_15
#define GPIO_LED_C GPIO_NUM_20
#define GPIO_LED_W GPIO_NUM_6
#define PWM_INVERT 0

void led_pwm_init() {
    gpio_reset_pin(GPIO_LED_C);
    gpio_set_direction(GPIO_LED_C, GPIO_MODE_DEF_OUTPUT);
    gpio_set_drive_capability(GPIO_LED_C, GPIO_DRIVE_CAP_3);
    gpio_reset_pin(GPIO_LED_W);
    gpio_set_direction(GPIO_LED_W, GPIO_MODE_DEF_OUTPUT);
    gpio_set_drive_capability(GPIO_LED_W, GPIO_DRIVE_CAP_3);

    ledc_timer_config(&(ledc_timer_config_t){
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_12_BIT,
        .timer_num = TIMER_UNIT,
        .freq_hz = PWM_FREQUENCY,
        .clk_cfg = LEDC_AUTO_CLK,
        .deconfigure = 0,
    });
    ledc_channel_config(&(ledc_channel_config_t){
        .gpio_num = GPIO_LED_C,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = TIMER_CHANNEL_C,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = TIMER_UNIT,
        .duty = 0,
        .hpoint = 0,
        .sleep_mode = LEDC_SLEEP_MODE_KEEP_ALIVE,
        .flags = {
            .output_invert = PWM_INVERT,
        },
    });
    ledc_channel_config(&(ledc_channel_config_t){
        .gpio_num = GPIO_LED_W,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = TIMER_CHANNEL_W,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = TIMER_UNIT,
        .duty = 0,
        .hpoint = 0,
        .sleep_mode = LEDC_SLEEP_MODE_KEEP_ALIVE,
        .flags = {
            .output_invert = PWM_INVERT,
        },
    });
    ledc_bind_channel_timer(LEDC_LOW_SPEED_MODE, TIMER_CHANNEL_C, TIMER_UNIT);
    ledc_bind_channel_timer(LEDC_LOW_SPEED_MODE, TIMER_CHANNEL_W, TIMER_UNIT);
}

void led_pwm_set_c(uint16_t duty) {
    ledc_set_duty(LEDC_LOW_SPEED_MODE, TIMER_CHANNEL_C, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, TIMER_CHANNEL_C);
}

void led_pwm_set_w(uint16_t duty) {
    ledc_set_duty(LEDC_LOW_SPEED_MODE, TIMER_CHANNEL_W, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, TIMER_CHANNEL_W);
}
