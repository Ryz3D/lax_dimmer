#include "poti_adc.h"

#include "esp_adc/adc_oneshot.h"

#define ADC_UNIT ADC_UNIT_1
#define ADC_CHANNEL_X ADC_CHANNEL_5
#define ADC_CHANNEL_Y ADC_CHANNEL_4

static adc_oneshot_unit_handle_t poti_adc_handle;

void poti_adc_init() {
    adc_oneshot_new_unit(&(adc_oneshot_unit_init_cfg_t){
        .unit_id = ADC_UNIT,
        .clk_src = ADC_DIGI_CLK_SRC_DEFAULT,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    }, &poti_adc_handle);
    adc_oneshot_config_channel(poti_adc_handle, ADC_CHANNEL_X, &(adc_oneshot_chan_cfg_t){
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_12,
    });
    adc_oneshot_config_channel(poti_adc_handle, ADC_CHANNEL_Y, &(adc_oneshot_chan_cfg_t){
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_12,
    });
}

double poti_adc_get_x() {
    static int adc_result;
    adc_oneshot_read(poti_adc_handle, ADC_CHANNEL_X, &adc_result);
    double res = fmin(1, fmax(-1, (double)(adc_result - 1633) / 1632.0));
    return fabs(res) < 0.05 ? 0 : res;
}

double poti_adc_get_y() {
    static int adc_result;
    adc_oneshot_read(poti_adc_handle, ADC_CHANNEL_Y, &adc_result);
    double res = fmin(1, fmax(-1, -(double)(adc_result - 1585) / 1585.0));
    return fabs(res) < 0.05 ? 0 : res;
}
