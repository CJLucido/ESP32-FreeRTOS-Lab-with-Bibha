#include<stdio.h>
#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
//maintaining data integrity in a multitasking system. Task 1 updates fully before task 2 tries to see the value
//other protection mechanism: taskENTER_CRITICAL() / taskEXIT_CRITICAL() for short protected operations
//vTaskSuspendAll() / xTaskResumeAll() to temporarily stop task scheduling
volatile int counter =0;

portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

void task1(void* pvParameter){//all these are called task entry functions
    int temp = 0;
    for(;;){
        printf("Task1 Start Update, Counter = %d\n", counter);
        //taskENTER_CRITICAL(&mux) //this is a macro, not a function. Since there are 2 cores we need to pass the reference to mux
        //taskENTER_CRITICAL suspends the scheduler and the interrupt also
        vTaskSuspendAll();

        temp = counter;

        temp++;

        for(long long i = 0; i<20000000; i++){//if this wasn't in the critical section you would see a context switch to task 2, and task 2 running multiple times until task 1 finished it's loop (we don't want that context switch UNTIL task 1 finishes)
            temp = temp;
        }//to force context switch, but it won't happen due to it being inside the critical section since the interrupt is suspended.
        //but if using the critical section, this is not good design. If you put the printf inside it you would get an error since the interrupt is suspended
        //if you use a suspend section instead (like what is uncommented here) then the scheduler is suspended BUT the interrupt is NOT, so you can put long tasks inside those sections, BUT THIS SHOULD STILL BE AVOIDED, it is not advisable to put long tasks like this in either section. Just use these to ensure the context switch happens correctly for small tasks!

        counter = temp;
        //taskEXIT_CRITICAL(mux)
        xTaskResumeAll();

        printf("Task1 End Update, Counter = %d\n", counter);

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void task2(void* pvParameter){
    for(;;){
        printf("Task2 sees counter = %d\n",counter);
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void app_main(){
    xTaskCreatePinnedToCore(task1, "task1", 4096, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(task2, "task2", 4096, NULL, 1, NULL, 1);

}
