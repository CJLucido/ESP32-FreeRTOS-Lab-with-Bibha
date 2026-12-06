#include<stdio.h>
#include<freertos/FreeRTOS.h>
#include<freertos/task.h>
#include<freertos/queue.h>

QueueHandle_t xQueue;

void vSenderTask(void* pvParameter){
    int32_t* valueToSend;
    valueToSend = (int32_t*)pvParameter;
    BaseType_t status;

    for(;;){
        status = xQueueSend(xQueue, valueToSend, pdMS_TO_TICKS(100));
        if(status != pdPASS){
            printf("can not send data\n");
        }
    }
}

void vReceiverTask(void* pvParameter){
    int32_t receivedValue;
    BaseType_t status;
    for(;;){
        if(uxQueueMessagesWaiting(xQueue) == 5){//note here 5 instead of 0 because we expect the queue to be full before we can start receiving values
            printf("The queue is Full\n");
        }
        status = xQueueReceive(xQueue, &receivedValue, 0);//note zero, because once the queue is full (and blocking the sender) we don't want it to wait to try and get data
        if(status == pdPASS){
            printf("The received value is %ld\n", receivedValue);
        }
    }
}

void app_main(void){
    xQueue = xQueueCreate(5, sizeof(int32_t));
    static uint32_t value1 = 100;
    static uint32_t value2 = 200;
    if(xQueue != NULL){
        //xTaskCreatePinnedToCore(vSenderTask, "Sender 1", 4096, &value1, 2, NULL, 1);//she had this commented out during the run, unsure wha would happen (I would think they would switch back and forth as each send Task got blocked by a full/filling queue
        xTaskCreatePinnedToCore(vSenderTask, "Sender 2", 4096, &value2, 2, NULL, 1);
        xTaskCreatePinnedToCore(vReceiverTask, "Receiver", 4096, NULL, 1, NULL, 1);
    }
}
