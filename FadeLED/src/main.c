#include "driver/ledc.h"
#include "driver/gpio.h"
#include "hal/ledc_types.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

int lookup[256] = {
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,
    1,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,
    2,  3,  3,  3,  3,  3,  3,  3,  4,  4,  4,  4,  4,  5,  5,  5,
    5,  6,  6,  6,  6,  7,  7,  7,  7,  8,  8,  8,  9,  9,  9, 10,
    10, 10, 11, 11, 11, 12, 12, 13, 13, 13, 14, 14, 15, 15, 16, 16,
    17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 24, 24, 25,
    25, 26, 27, 27, 28, 29, 29, 30, 31, 32, 32, 33, 34, 35, 35, 36,
    37, 38, 39, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 50,
    51, 52, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 66, 67, 68,
    69, 70, 72, 73, 74, 75, 77, 78, 79, 81, 82, 83, 85, 86, 87, 89,
    90, 92, 93, 95, 96, 98, 99,101,102,104,105,107,109,110,112,114,
    115,117,119,120,122,124,126,127,129,131,133,135,137,138,140,142,
    144,146,148,150,152,154,156,158,160,162,164,167,169,171,173,175,
    177,180,182,184,186,189,191,193,196,198,200,203,205,208,210,213,
    215,218,220,223,225,228,231,233,236,239,241,244,247,249,252,255 };

#define FADE_SPD 20 //Inverted (high numbers -> slower fading)
#define CHANNEL 0
void app_main(void)
{
    //ledc_fade_func_install(0);
    ledc_timer_config_t ledc_timer = { 
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution =  LEDC_TIMER_8_BIT,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = 5000,   
        .clk_cfg = LEDC_AUTO_CLK     
    };

    ledc_channel_config_t ledc_channel = {
        .gpio_num = 4,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = CHANNEL,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0,
        .sleep_mode = LEDC_SLEEP_MODE_NO_ALIVE_NO_PD,
    };
    
    if (ledc_timer_config(&ledc_timer) != ESP_OK) return;
    if (ledc_channel_config(&ledc_channel) != ESP_OK) return;

    /*
        This code is changed from the below code to create a more linearized led
        fade.
    */
    while (1){
        for (int i = 0; i < 256; i++){
            ledc_set_duty(LEDC_LOW_SPEED_MODE, 0,lookup[i]);
            ledc_update_duty(LEDC_LOW_SPEED_MODE, CHANNEL);
            vTaskDelay(FADE_SPD / portTICK_PERIOD_MS);

        }
        for (int i = 255; i >= 0; i--){
            ledc_set_duty(LEDC_LOW_SPEED_MODE, CHANNEL,lookup[i]);
            ledc_update_duty(LEDC_LOW_SPEED_MODE, CHANNEL);
            vTaskDelay(FADE_SPD / portTICK_PERIOD_MS);

        }
    }
    /*
        One way to do the led fading that does not account for the greater perceived brightness
        this way is simpler and does not require the lookup array and replaces the above while
        loop.
    */
    // while(1){
    //     ledc_set_fade_with_step(LEDC_LOW_SPEED_MODE, 0,255, 1, 20);   
    //     ledc_fade_start(LEDC_LOW_SPEED_MODE, 0, LEDC_FADE_WAIT_DONE);
    //     ledc_set_fade_with_step(LEDC_LOW_SPEED_MODE, 0,0, 1, 20);   
    //     ledc_fade_start(LEDC_LOW_SPEED_MODE, 0, LEDC_FADE_WAIT_DONE);
    // }
}   
