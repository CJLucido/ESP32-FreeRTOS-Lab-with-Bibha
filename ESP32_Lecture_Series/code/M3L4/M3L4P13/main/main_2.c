#include<stdio.h>
#include"freertos/FreeRTOS.h"
#include"driver/gpio.h"
#include"freertos/task.h"//note these 2 other header files
#include"freertos/queue.h"//note these 2 other header files

//Fix for race condition with a queue! The while loop in main isn't overwriting what happened during the ISR.

QueueHandle_t inc_queue;

volatile uint32_t counter = 0;
volatile uint32_t main_tries = 0;
volatile uint32_t isr_tries = 0;

void IRAM_ATTR ISR(void* arg){
    gpio_intr_disable(4);
    uint8_t src = 1;//token/flag showing it came from the ISR (in the counter_task condition)
    xQueueSendFromISR(inc_queue, &src, NULL);//token sent to queue rather than performing an increment in the ISR directly
    gpio_intr_enable(4);
}

void counter_task(void* arg){
    uint8_t src;
    while(1){
        if(xQueueReceive(inc_queue, &src, portMAX_DELAY)){//wait until anything enters the queue
            counter++;
            if(src == 1){//using the ISR token (identifier)
                isr_tries++;
            }else{
                main_tries++;
            }
        }
    }
}

void app_main(){
    inc_queue = xQueueCreate(500, sizeof(uint8_t));
    xTaskCreate(counter_task, "Consumer", 2048, NULL, 1, NULL);//create the non-ISR task entry function defined above
    gpio_isr_register(ISR, NULL, ESP_INTR_FLAG_LOWMED, NULL);
    gpio_reset_pin(4);
    gpio_set_direction(4, GPIO_MODE_INPUT);
    gpio_pulldown_en(4);

    gpio_intr_disable(4);
    gpio_set_intr_type(4, GPIO_INTR_ANYEDGE);
    gpio_intr_enable(4);

    uint32_t sent = 0;

    while(sent<2000000){
        uint8_t src = 0;//main_tries flag/token/identifier
        xQueueSend(inc_queue, &src, 0);//task that is being counted by main_tries in counter_task, the 0 wait here means that sends from here can be lost if the queue is full
        sent++;
    }

    vTaskDelay(pdMS_TO_TICKS(500));

    uint32_t expected = main_tries + isr_tries;
    printf("Main Tries: %lu\n", main_tries);
    printf("ISR_Tries: %lu\n", isr_tries);

    printf("Expected Value: %lu\n", expected);
    printf("Actual Value: %lu\n", counter);

    printf("Loss: %lu\n", expected - counter);//the queue is the SOLE owner of the counter so we have 0 loss (even though we lost some sends from the while loop, the number of main_tries and isr_tries expected actually matched the counter)
    //i.e., we didn't lose any of the ones that actually made it to the queue (the only thing ever happening on this queue was the counter_task)
}
