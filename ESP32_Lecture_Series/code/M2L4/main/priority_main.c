#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"

static const uint32_t delay_count = 100000;

void vTask1(void* pvParameters);
void vTask_ALter1(void* pvParameters);
void vTask_ALter2(void* pvParameters);

TaskHandle_t xTask1Handle = NULL;
TaskHandle_t xTask2Handle = NULL;

void app_main(void)
{
    //xTaskCreatePinnedToCore(vTask1,"Task1", 4096, "From Task 1", 1, NULL, 1);The first of these commented out ones wouldn't run because Task2 has a higher priority at every Tick Interrupt
    //xTaskCreatePinnedToCore(vTask1,"Task2", 4096, "From Task 2", 2, NULL, 1);// 4096 is stack size, different tasks can have different amounts of memory alloted to them
    xTaskCreatePinnedToCore(vTask_ALter1,"Task1", 4096, "From Task 1", 2, &xTask1Handle, 1);//the priorities of these were increased so that they could be set with the minus 2 logic below
    xTaskCreatePinnedToCore(vTask_ALter2,"Task2", 4096, "From Task 2", 3, &xTask2Handle, 1);

}

void vTask1(void* pvParameters){
    char* task_name = (char*)pvParameters; //casting to character pointer because it is a void pointer param
    volatile uint32_t count; // volatile means it won't be cleaned up by the compiler
    for(;;){ //;; infinite loop
        printf("%s\n", task_name);
        for(count = 0; count<delay_count; count++){

        }

    }
}

//by controlling the priority of Task 2 (changing it over the loops) we can ensure that both tasks are sent to the Running state (every other time slice)
void vTask_ALter1(void* pvParameters){
    UBaseType_t uxPriority;
    volatile uint32_t count;
    uxPriority = uxTaskPriorityGet(NULL); //NULL gives the priority of the currently executing task. To specify a specific task you have to pass in the handler (last param of the creation fn)
    for(;;){
        printf("Task 1 is running\n");
        vTaskPrioritySet(xTask2Handle,(uxPriority + 1));//NOTE this is ALSO only affecting Task2
        for(count=0; count<delay_count; count++){

        }

    }
}
void vTask_ALter2(void* pvParameters){
    UBaseType_t uxPriority;
    volatile uint32_t count;
    uxPriority = uxTaskPriorityGet(NULL);
    for(;;){
        printf("Task 2 is Running\n");
        vTaskPrioritySet(NULL, (uxPriority - 2)); //whatever the current task running is, subtract from it's priority. since the values are 2 and 3, whichever one is running will automatically be shifted to less than the other and the other will run after the Tick Interval
        for(count=0; count<delay_count; count++){

        }
    }
}
