#include<stdio.h>
#include"freertos/FreeRTOS.h"
#include"freertos/task.h"

TaskHandle_t countingTaskHandle;
TaskHandle_t waitTaskHandle;

//only the final value will survive and the first 4 will be lost

//receiver task
void CountingTask(void* pv){
    int wakeCount = 0;
    for(;;){
        //ulTaskNotifyTake will persist all values that it missed while blocked (during the 500ms after the first WaitTask). So the count will show 1 but then jump to 4 and then go backwards (order of most recently received: 3,2,1)
        uint32_t val = ulTaskNotifyTake(//the value is a count based on the eAction given below (eIncrement)
        pdFALSE,//xClearCountOnExit set to false so task notification var is not cleared on exit
        portMAX_DELAY//xTicksToWait set to this to wait indefinitely
        );
        wakeCount++;
        printf("[Counting #%d] consumed 1 token (val = %lu)\n", wakeCount, val);

        vTaskDelay(pdMS_TO_TICKS(500));//placeholder to resemble processing time
    }
}

//receiver task
void WaitTask(void* pv){
    uint32_t val;//to store task notification value
    int wakeCount = 0;
    for(;;){
        //xTaskNotifyWait will NOT persist values missed during the wait time! so 10 will show initially and then 20,30,40 will be lost, while 50 is shown on its last run
        xTaskNotifyWait(
            0x00000000,//ulBitsToClearOnEntry set to this to not clear them on entry
            0xFFFFFFFF,//ulBitsToClearOnExit set to this to clear all bits on exit
            &val,//pulNotificationValue set to this to store the value
            portMAX_DELAY);
        wakeCount++;
        printf("[Wait #%d] got value = %lu\n", wakeCount, val);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void Sender(void* pv){
    vTaskDelay(pdMS_TO_TICKS(2000));
    printf("Sender will fire 5 Notification to the two tasks\n");
    uint32_t value[5] = {10, 20, 30, 40, 50};
    for(int i =0; i<5; i++){
        xTaskNotify(countingTaskHandle, 0, eIncrement);//xTaskNotifyGive() is a function that combines all of xTaskNotify(countingTaskHandle, 0, eIncrement); it's an implementation of notify as a counting semaphore
        xTaskNotify(waitTaskHandle, value[i], eSetValueWithOverwrite);//eSetValueWithOverwrite tells the FreeRTOS kernel how to modify the destination task's internal 32-bit notification value when that data arrives.
//Without it, xTaskNotify() wouldn't know whether to replace the target task's existing value, add to it, set specific bits, or leave it untouched. The action forces FreeRTOS to write value[i] into waitTaskHandle's notification slot—even if waitTaskHandle hasn't woken up yet to read the previous number
    }
    vTaskDelete(NULL);//we just want to send from this task once so we delete it on the first run
}

void app_main(void){
    xTaskCreatePinnedToCore(CountingTask, "CountingTask", 2048, NULL, 2, &countingTaskHandle, 1);
    xTaskCreatePinnedToCore(WaitTask, "WaitTask", 2048, NULL, 2, &waitTaskHandle, 1);
    xTaskCreatePinnedToCore(Sender, "Sender", 2048, NULL, 1, NULL, 1);

}








