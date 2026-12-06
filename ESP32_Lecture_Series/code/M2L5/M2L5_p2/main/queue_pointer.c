#include<stdio.h>
#include<freertos/FreeRTOS.h>
#include<freertos/task.h>
#include<freertos/queue.h>

typedef struct{
    int id;
    char message[32];
} data_t;

QueueHandle_t xQueue;

void sender_task(void* pvParameter){
    data_t* ptr;
    for(;;){
        ptr = (data_t*)malloc(sizeof(data_t));//malloc means Memory ALLOCation -dynamically reserves a block of memory of a specific size on the heap at runtime and returns a pointer to the start of that block.
        //it let's your program request memory on the fly (not static/set at runtime) - otherwise the memory will leak
        //heap (a large pool of free memory separate from the function call stack)
        //memory leak in C occurs when a program allocates memory on the heap (using functions like malloc(), calloc(), or realloc()) and fails to release it with free() after it is no longer needed
        //so basically it's the overuse of memory at a growing rate
        if(ptr == NULL){
            printf("Memory allocation failed");
            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }
        ptr->id = 1;//accessing/modifying variable of a structure. automatically dereferences the pointer and accesses the field in one step. It is a clean shorthand for (*ptr).id = 1;
        //for this to work, ptr is name of a pointer to a struct, not the name of the actual struct variable. Also it can't be null. Also it must point to valid, allocated memory
        snprintf(ptr->message, sizeof(ptr->message), "Hello from Sender");//writing in the buffer (copying the listing/pointer into the buffer)
        xQueueSend(xQueue, &ptr, 0);
    }
}

void receiver_task(void* pvParameter){
    data_t *receivePtr;//will receive the address
    BaseType_t xstatus;
    for(;;){
        xstatus = xQueueReceive(xQueue, &receivePtr, pdMS_TO_TICKS(100));
        if(xstatus==pdPASS){
            printf("ID: %d, Message : %s\n", receivePtr->id, receivePtr->message);//take the data from that address
            //Very important
            free(receivePtr);//deallocating heap memory so you don't have a memory leak
        }

    }
}

void app_main(){
    xQueue = xQueueCreate(5, sizeof(data_t*));//data_T* is a pointer, so on 32 bit architecture it is 4 bytes, on 64-bit it would be 8, on 8 or 16-bit it would be 2
    if(xQueue == NULL){
        printf("Queue Creation failed\n");
    }else{
        xTaskCreatePinnedToCore(sender_task, "Sender", 4096, NULL, 1, NULL, 1);
        xTaskCreatePinnedToCore(receiver_task, "Receiver", 4096, NULL, 2, NULL, 1);
    }


}
