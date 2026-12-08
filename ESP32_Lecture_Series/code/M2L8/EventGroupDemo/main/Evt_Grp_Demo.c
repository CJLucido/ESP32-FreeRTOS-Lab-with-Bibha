#include<stdio.h>
#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
#include"freertos/event_groups.h"

//this will set the bit 0 of the event group
#define WIFI_CONNECTED_BIT (1<<0)
//the bit 1 of the event group
#define SENSOR_READY_BIT   (1<<1)

EventGroupHandle_t eventGroup;

void wifiTask(void* pv){
    printf("Wifi Task: Connecting....\n");
    vTaskDelay(pdMS_TO_TICKS(2000));
    printf("Wifi Task: Connected...\n");
    xEventGroupSetBits(eventGroup,WIFI_CONNECTED_BIT);//setting it to true. xEventGroupClearBits(eventGroup, WIFI_CONNECTED_BIT) or xEventGroupClearBitsFromISR(eventGroup, WIFI_CONNECTED_BIT) to set that bit back to 0 but here we are doing it with the clear setting below
    vTaskDelete(NULL);
}

void sensorTask(void* pv){
    printf("Sendor Task: Initilizing....\n");
    vTaskDelay(pdMS_TO_TICKS(2000));
    printf("Sensor Task: ready...\n");
    xEventGroupSetBits(eventGroup,SENSOR_READY_BIT);
    vTaskDelete(NULL);
}

void processingTask(void* pv){
    printf("Processing Task: Waiting for events....\n");
    xEventGroupWaitBits(eventGroup,
                        WIFI_CONNECTED_BIT | SENSOR_READY_BIT,// bitwise OR not logical OR...Bitwise OR — combines individual bits into a single bitmask (e.g., BIT0 | BIT1 becomes 0b00000011)
                        pdTRUE,//clear bits on exit is true
                        pdTRUE,//Even though | means OR at the bit level, wait for all bits was set to true here
                        portMAX_DELAY//block until the bits are set!!!!
                    );
    printf("Processing Task: All Conditions set processing Data...\n");
    vTaskDelete(NULL);
}

void app_main(){
    eventGroup = xEventGroupCreate();//creates a 32 bit dtype

    xTaskCreatePinnedToCore(wifiTask, "WIFI", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(sensorTask, "SENSOR", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(processingTask, "PROCESSING", 2048, NULL, 1, NULL, 1);

}
