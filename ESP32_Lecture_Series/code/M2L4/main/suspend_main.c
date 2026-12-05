#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"


void TaskSusp1(void* pvParameters);
void TaskSusp2(void* pvParameters);

TaskHandle_t taskhandle1 = NULL;
TaskHandle_t taskhandle2 = NULL;

void app_main(){
    xTaskCreatePinnedToCore(TaskSusp1, "Task1", 4096, "NULL", 1, &taskhandle1, 1);
    xTaskCreatePinnedToCore(TaskSusp2, "Task2", 4096, "NULL", 1, &taskhandle2, 1);
    vTaskDelay(pdMS_TO_TICKS(100));
}

void TaskSusp1(void* pvParameters){
    for(;;){//infinite loops are useful if you aren't doing what is happening in delete_main.c
        //running state...//
        vTaskDelay(pdMS_TO_TICKS(500)); //from running to blocked state
        printf("From Task 1 Resume Task 2\n");
        vTaskResume(taskhandle2); //from suspend to running state. if the task is not suspended then it won't do anything (won't restart it), if it is suspended then it will resume it. if it doesn't exist hen it will crash
        printf("From Task 1 Suspend Task 1\n");
        printf("..........................\n");
        vTaskSuspend(taskhandle1);//from running to suspended state. because we are suspending this same task, you could have put null here instead of the task handler
    }
}
void TaskSusp2(void* pvParameters){
    for(;;){
        vTaskDelay(pdMS_TO_TICKS(500));
        printf("From Task 2 Resume Task 1\n");
        vTaskResume(taskhandle1);
        printf("From Task 2 Suspend Task 2\n");
        printf("..........................\n");
        vTaskSuspend(NULL);
    }
}


