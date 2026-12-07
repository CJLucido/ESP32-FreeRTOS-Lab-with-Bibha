#include<stdio.h>
#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
#include"freertos/semphr.h"

SemaphoreHandle_t parkinglot;

void carTask(void* pvParameter){//taking up the resource of the parkingLot
    int carID = (int)pvParameter;//this isn't typical, or shouldn't be. What you should actually do is cast it to an int pointer and then take the value out of it

    for(;;){
        printf("Car %d arriving at parkinglot\n", carID);

        //Try to take the resource
        xSemaphoreTake(parkinglot, portMAX_DELAY);

        printf("Car %d Parked\n", carID);

        //Car stays in the patking lot for 5 sec
        vTaskDelay(pdMS_TO_TICKS(5000));

        printf("Car %d Leaving the Parking lot\n", carID);

        //Release the parking lot
        xSemaphoreGive(parkinglot);

        //Wait for 3 secs before coming back
        vTaskDelay(pdMS_TO_TICKS(3000));

    }
}

void app_main(){
    parkinglot = xSemaphoreCreateCounting(3, 3);// counting semaphore maintains a number that represents a limited number of resources. It goes up when resources are available and down when resources are more limited
// at 0 all ready tasks are blocked
    //first 3 is how many spaces, second 3 is how many are available at start
    
    //Car Task
    xTaskCreatePinnedToCore(carTask, "Car1", 2048, (void*)1,//this allows us to cast it directly to int in the carTask, but if we didn't make it a void pointer here we would have to do it the other way (which would be better)
        1, NULL, 1);
    xTaskCreatePinnedToCore(carTask, "Car2", 2048, (void*)2, 1, NULL, 1);
    xTaskCreatePinnedToCore(carTask, "Car3", 2048, (void*)3, 1, NULL, 1);
    xTaskCreatePinnedToCore(carTask, "Car4", 2048, (void*)4, 1, NULL, 1);
    xTaskCreatePinnedToCore(carTask, "Car5", 2048, (void*)5, 1, NULL, 1);
}
