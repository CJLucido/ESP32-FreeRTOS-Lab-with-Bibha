#include<stdio.h>
#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
#include"freertos/event_groups.h"

#define TASK_A_BIT (1<<0)
#define TASK_B_BIT (1<<1)
//set the 3rd bit (bit 2) as Task C's bit
#define TASK_C_BIT (1<<2)

//bitwise OR, combining all the bits
#define ALL_SYNC_BITS (TASK_A_BIT | TASK_B_BIT | TASK_C_BIT)

EventGroupHandle_t sync_evt_grp;

//Task A
void taskA(void* pv){
    for(;;){//because they are all infinite loops, once they are done waiting at the synchronization point they will all restart
        printf("TASK A: Doing Work......\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
        printf("TASK A: Waiting at Sync Point....\n");

        xEventGroupSync(//Task A must wait for the bits of B and C 
            sync_evt_grp,//saying what event group it is part of
            TASK_A_BIT,//setting Task A's bit so the other 2 can see it in the sync
            ALL_SYNC_BITS,//what actually says they are all set...the combined thing changes. It's like their state, so the whole value is for state management
            portMAX_DELAY);
        printf("TASK A: Synchronized and continuing...\n\n");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

//Task B
void taskB(void* pv){
    for(;;){
        printf("TASK B: Doing Work......\n");
        vTaskDelay(pdMS_TO_TICKS(2000));
        printf("TASK B: Waiting at Sync Point....\n");

        xEventGroupSync(
            sync_evt_grp,
            TASK_B_BIT,
            ALL_SYNC_BITS,
            portMAX_DELAY);
        printf("TASK B: Synchronized and continuing...\n\n");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

//Task C
void taskC(void* pv){
    for(;;){
        printf("TASK C: Doing Work......\n");
        vTaskDelay(pdMS_TO_TICKS(3000));
        printf("TASK C: Waiting at Sync Point....\n");

        xEventGroupSync(
            sync_evt_grp,
            TASK_C_BIT,
            ALL_SYNC_BITS,
            portMAX_DELAY);
        printf("TASK C: Synchronized and continuing...\n\n");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void app_main(){
    sync_evt_grp = xEventGroupCreate();

    xTaskCreatePinnedToCore(taskA, "Task A", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(taskB, "Task B", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(taskC, "Task C", 2048, NULL, 1, NULL, 1);
}
