#include <stdio.h>
#include <inttypes.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>


volatile uint32_t ulCounter = 0;

void vApplicationIdleHook(void){ //this won't run unless added to the component config, idf.py menuconfig> component config>freertos>kernel>check configUSE_IDLE_HOOK (need to press spacebar)>press ESC until you can save the configuration
//use this space for unimportant or housekeeping work (run it during idle task)
    ulCounter++;
    if(ulCounter%100 == 0){
        printf("%ld -->\n", ulCounter);
    }
}

void vTaskFunction(void* pvParameters){
    char* pcTaskName;
    pcTaskName = (char*)pvParameters;
    for(;;){
        printf("%s -- > %ld\n", pcTaskName, ulCounter);
            vTaskDelay(pdMS_TO_TICKS(250));
    }
}

void app_main(void){
    xTaskCreatePinnedToCore(vTaskFunction,"Task 1", 4096, "From Task 1", 1, NULL, 1);
}
