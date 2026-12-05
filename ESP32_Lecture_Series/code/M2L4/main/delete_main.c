#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"

void TaskDel1(void* pvParameters);
void TaskDel2(void* pvParameters);

void app_main(){
    xTaskCreatePinnedToCore(TaskDel1, "Task1", 4096, "NULL", 1, NULL, 1);
}
//no infinite loop is needed to create the loop because it's like a seesaw. Without the delete staements 2 of the same task would be created which would trigger an error and the whole thing will abort.
void TaskDel1(void* pvParameters){
    vTaskDelay(pdMS_TO_TICKS(500));//delay the task for 500ms
    printf("From Task 1 creating Task 2..........\n");
    xTaskCreatePinnedToCore(TaskDel2, "Task2", 4096, NULL, 1, NULL, 1);
    printf("From Task 1 deleting Task 1..........\n");
    printf(".....................................\n");
    vTaskDelete(NULL);//since null is passed it will delete itself. once that happens task2 will happen, create the next task 1 and then delete itself
}
void TaskDel2(void* pvParameters){
    vTaskDelay(pdMS_TO_TICKS(500));
    printf("From Task 2 creating Task 1..........\n");
    xTaskCreatePinnedToCore(TaskDel1, "Task1", 4096, NULL, 1, NULL, 1);
    printf("From Task 2 deleting Task 2..........\n");
    printf(".....................................\n");
    vTaskDelete(NULL);
}
