#include<stdio.h>
#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
#include"freertos/semphr.h"

//the program won't crash! it will just get stuck!

SemaphoreHandle_t mutex1;
SemaphoreHandle_t mutex2;

void taskA(void* pv){
    for(;;){
        printf("Task A: Trying to take mutex 1\n");
        xSemaphoreTake(mutex1, portMAX_DELAY);
        printf("Task A Takes mutex1\n");

        vTaskDelay(pdMS_TO_TICKS(100));//forced task switch

        printf("Task A: Trying to take mutex 2\n");
        xSemaphoreTake(mutex2, portMAX_DELAY);
        printf("Task A Takes mutex2\n");

        xSemaphoreGive(mutex2);//note that it never got mutex2 because B never gave it since it would have had to get mutex1 first
        xSemaphoreGive(mutex1);//mutex1 was never freed here, protocol above never finished

        vTaskDelay(pdMS_TO_TICKS(1000));

    }
}

void taskB(void* pv){
    for(;;){
        printf("Task B: Trying to take mutex 2\n");
        xSemaphoreTake(mutex2, portMAX_DELAY);
        printf("Task B Takes mutex2\n");

        vTaskDelay(pdMS_TO_TICKS(100));//forced task switch

        printf("Task B: Trying to take mutex 1\n");
        xSemaphoreTake(mutex1, portMAX_DELAY);
        printf("Task B Takes mutex1\n");

        xSemaphoreGive(mutex1);//similar blocking here
        xSemaphoreGive(mutex2);

        vTaskDelay(pdMS_TO_TICKS(1000));

    }
}

void app_main(){
    mutex1 = xSemaphoreCreateMutex();
    mutex2 = xSemaphoreCreateMutex();

    xTaskCreatePinnedToCore(taskA, "Task A", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(taskB, "Task B", 2048, NULL, 1, NULL, 1);

}
