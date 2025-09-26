#include "charge_pump_pwm.h"

#include "driver/gpio.h"
#include "driver/gptimer.h"

#define GPIO_CHARGE_PUMP GPIO_NUM_7
#define CHARGE_PUMP_TICKS 10000
#define CHARGE_PUMP_ALARM 10

static uint8_t pin_state = 0;
static bool charge_pump_timer_alarm_cb(gptimer_handle_t timer, const gptimer_alarm_event_data_t *edata, void *user_ctx) {
    gpio_set_level(GPIO_CHARGE_PUMP, pin_state = !pin_state);
    return false;
}

void charge_pump_pwm_init() {
    gpio_reset_pin(GPIO_CHARGE_PUMP);
    gpio_set_direction(GPIO_CHARGE_PUMP, GPIO_MODE_DEF_OUTPUT);
    gpio_set_drive_capability(GPIO_CHARGE_PUMP, GPIO_DRIVE_CAP_3);

    gptimer_handle_t charge_pump_timer = NULL;
    gptimer_new_timer(&(gptimer_config_t){
        .clk_src = GPTIMER_CLK_SRC_DEFAULT,
        .direction = GPTIMER_COUNT_UP,
        .resolution_hz = CHARGE_PUMP_TICKS,
        .intr_priority = 1,
        .flags = {
            .intr_shared = 0,
            .allow_pd = 0,
            .backup_before_sleep = 0,
        },
    }, &charge_pump_timer);
    gptimer_set_alarm_action(charge_pump_timer, &(gptimer_alarm_config_t){
        .reload_count = 0,
        .alarm_count = CHARGE_PUMP_ALARM,
        .flags = {
            .auto_reload_on_alarm = 1,
        },
    });
    static gptimer_event_callbacks_t event_callbacks = {
        .on_alarm = charge_pump_timer_alarm_cb,
    };
    gptimer_register_event_callbacks(charge_pump_timer, &event_callbacks, NULL);
    gptimer_enable(charge_pump_timer);
    gptimer_start(charge_pump_timer);
}
