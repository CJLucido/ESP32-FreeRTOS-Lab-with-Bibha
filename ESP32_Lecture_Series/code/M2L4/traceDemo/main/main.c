#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_app_trace.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "esp_trace.h"
#include "soc/uart_pins.h"
#include"esp_log.h"
#include "esp_system.h"
//understanding the runtime behavior (tracing timing) is more difficult than writing the app itself
//tracing is a technique where system events, timing, info and app data are continuously recorded and streamed to offline or live analysis
//esp-idf has a trace component to help
//https://github.com/espressif/esp-idf/tree/release/v6.0/components/esp_trace
//core manages buffering and flow control, Ports can use UART (with encoder_sysview.c library) and JTAG
//trace libraries affect how trace events are encoded and interpreted. SEGGER SystemView is the most common
static const char *TAG = "demo";

esp_trace_open_params_t esp_trace_get_user_params(void)
{
    static esp_apptrace_config_t app_trace_config = APPTRACE_CONFIG_DEFAULT();
#if CONFIG_APPTRACE_DEST_UART
    /* Override default values to use console pins as a uart channel */
    app_trace_config.dest_cfg.uart.tx_pin_num = U0TXD_GPIO_NUM;
    app_trace_config.dest_cfg.uart.rx_pin_num = U0RXD_GPIO_NUM;
#endif

    esp_trace_open_params_t trace_params = {
        .core_cfg = NULL,
        .encoder_name = "sysview",
        .encoder_cfg = NULL,
        .transport_name = "apptrace",
        .transport_cfg = &app_trace_config,
    };
    return trace_params;
}

void task1(void* params){
    
    for(;;){
        ESP_LOGI(TAG, "Hello from sysview_tracing example!");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void task2(void* params){
    
    for(;;){
        ESP_LOGI(TAG, "Hello from sysview_tracing example!");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void app_main(void)
{
    xTaskCreatePinnedToCore(task1, "Task1", 4096, NULL, 3, NULL, 0);
    xTaskCreatePinnedToCore(task2, "Task2", 4096, NULL, 3, NULL, 0);
    
}
