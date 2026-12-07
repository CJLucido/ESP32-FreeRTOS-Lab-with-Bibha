#include<stdio.h>
#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
#include"freertos/semphr.h"

SemaphoreHandle_t dataSem; //NEVER SEES THE VALUES BEING SENT, only whether they CAN be sent (through signals)

int sharedNumber = 0;//shared resource that the semaphor is controlling when it can be updated

void producerTask(void* pvParameter){ //creating a number every second
    int num = 1;
    for(;;){
        vTaskDelay(pdMS_TO_TICKS(1000));

        sharedNumber = num;

        printf("Producer generated a number %d\n", sharedNumber);

        xSemaphoreGive(dataSem);//tells the semaphor that the data is ready (doesn't force it to the shared resource, the semaphor allows it to be sent (signals that it can be sent) when the current task providing it data completes)

        num++;
    }
}

void oddTask(void* pv){
    for(;;){
        xSemaphoreTake(dataSem, portMAX_DELAY);//checks the semaphore and waits the specified time for it to be available, if it is available then it TAKES it and the semaphore is unavailable until it is GIVEN again
        //the semaphore will first go to the longest task waiting for it! whether that task can do anything with it depends on the logic within it. If it can't then it should probably give it back
        //otherwise you will have to wait for the start of the program, that originally gave it (producerTask here), to run again
        if(sharedNumber %2 == 1){
            printf("Odd Task processing %d\n", sharedNumber);
        } else {
            xSemaphoreGive(dataSem); //here it is giving it back immediately if it doesn't need it, but you could get rid of the else statement and the code would work IF the Task delay in app_main was removed (just won't be optimized) 
        }

    }
}

void evenTask(void* pv){
    for(;;){
        xSemaphoreTake(dataSem, portMAX_DELAY);
        if(sharedNumber %2 == 0){
            printf("Even Task processing %d\n", sharedNumber);
        }  else {
            xSemaphoreGive(dataSem);
        }
    }
}

void app_main(){
    dataSem = xSemaphoreCreateBinary();//synchronization method

    xTaskCreatePinnedToCore(producerTask, "Producer", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(evenTask, "Even Task", 2048, NULL, 1, NULL, 1);
    vTaskDelay(1);//Makes it out of sync! this will make it so that the odd task waits the whole time the even task waits, meaning the even task would never see the semaphore-available signal! So because of this you need the else statements in the odd and even tasks
    xTaskCreatePinnedToCore(oddTask, "Odd Task", 2048, NULL, 1, NULL, 1);
    
    
}
