#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


void vTaskENtryFunction(void* pvParameters);//A void* is a generic pointer that holds a raw memory address without knowing what kind of data lives at that address.
void vTaskFunctiondelayuntil(void* pvParameters);
void vContinuousTask(void* pvParameters);
void vPeriodicTask(void* pvParameters);

//you don't want to supress the idle task fully, it needs to run to clear the memory of the microcontroller so no crude loops!

void app_main(){
    //xTaskCreatePinnedToCore(vTaskENtryFunction, "Task1", 4096, "From Task 1", 1, NULL, 1);
    //xTaskCreatePinnedToCore(vTaskENtryFunction, "Task2", 4096, "From Task 2", 2, NULL, 1);
    //xTaskCreatePinnedToCore(vTaskFunctiondelayuntil, "Task1", 4096, "From Task 1", 1, NULL, 1);
    //xTaskCreatePinnedToCore(vTaskFunctiondelayuntil, "Task2", 4096, "From Task 2", 2, NULL, 1);
    xTaskCreatePinnedToCore(vContinuousTask, "Task1", 4096, "From Task 1", 1, NULL, 1);
    xTaskCreatePinnedToCore(vContinuousTask, "Task2", 4096, "From Task 2", 1, NULL, 1);
    xTaskCreatePinnedToCore(vPeriodicTask, "Task3", 4096, "From Task 3", 2, NULL, 1);

}

void vTaskENtryFunction(void* pvParameters){
    char* pcParams = (char*)pvParameters;//there are no string dtypes in C. This is pointing to the first bytes address and saying "since it's a char type, read every following address in sequential order until you hit the end of the address, which is marked with a null terminator, a hidden /0"
    const TickType_t xdelay1000ms = pdMS_TO_TICKS(1000); //FreeRTOS talks in ticks so you have to define what they are
    for(;;){
        vTaskDelay(xdelay1000ms); //idle task is allowed to run because both tasks are delayed (blocked) for so long (1 second) i.e., their delay times overlapped: this kind of loop with the proper function allows both tasks to execute, a crude loop will only allow the task with higher priority to execute
        printf("%s\n", pcParams);//prints "From Task...
    }
}

void vTaskFunctiondelayuntil(void* pvParameters){
    char* pcParams = (char*)pvParameters;
    const TickType_t xdelay1000ms = pdMS_TO_TICKS(1000);
    TickType_t xLastWakeTick = xTaskGetTickCount();
    for(;;){
        vTaskDelayUntil(&xLastWakeTick ,xdelay1000ms); //used where we want periodicity - it actually keeps track of time of when the task last unblocked (woke up), ensuring a fixed execution frequency (no drift) regardless of task runtime. By knowing the last start time is can know the exact remaining ticks until it should be called again. in contrast, vTaskDelay happens whenever it can
         //periodicity is especially important for things that need to be adjusted FAST. Motors, position sensors, frequency filters, etc. all need to have known time slices to adjust properly or you may get physical jitters, exponentially increasing location drift, etc.
        //it doesn't matter for things like blinking LEDs
        printf("%s\n", pcParams);
    }
}

void vContinuousTask(void* pvParameters){
    char* pcTaskName;
    pcTaskName = (char*)pvParameters;// this is a weird variable name, it is still passing in "From Task..."
    for(;;){
        for(int i =0; i<10000; i++){//bad loop but will still be interrupted by higher priority Task 3

        }
        printf("Continuous task %s is running\n", pcTaskName);
    }
}
void vPeriodicTask(void* pvParameters){
    char* pcParams = (char*)pvParameters;
    const TickType_t xdelay1000ms = pdMS_TO_TICKS(1000);
    TickType_t xLastWakeTick = xTaskGetTickCount();
    for(;;){
        printf("%s Periodic Task is running\n", pcParams);
        vTaskDelayUntil(&xLastWakeTick ,xdelay1000ms); // Task 3 can only interrupt because of the periodicity
    }
}
