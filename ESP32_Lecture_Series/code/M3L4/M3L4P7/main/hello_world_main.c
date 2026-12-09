#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
#include"freertos/queue.h"
#include"driver/gpio.h"

//NO TICK COUNTERS REQUIRED DUE TO THE SCHEDULER! BUT STILL USING POLLING!

static QueueHandle_t gesture_queue;

#define EVENT_SHORT_PRESS 1
#define EVENT_LONG_PRESS 2

//Button task - doesn't know about LEDs or heartbeat, just puts tasks with event data in the queue
void button_task(void* pvParam){
    int state =0;
    int holdTicks = 0;
    while(1){
        int i = gpio_get_level(4);//get the level (high/low) of pin 4
        switch(state){//state of last pass
            case 0:
                if(i == 1){//just pressed if last was 0 but now 1
                    state = 1;
                    holdTicks = 0;
                }
                break;
            case 1:
                if(i == 1){//btn was pressed and is still pressed
                    holdTicks++;//increment/record how long it is being held
                } else {//btn is no longer pressed so see how long it was pressed (holdTicks is no longer being incremented)
                    state = 0;
                    int event = (holdTicks >= 20) ? EVENT_LONG_PRESS : EVENT_SHORT_PRESS;//give this var a value and send it in the packet below
                    xQueueSend(gesture_queue,&event,//this is putting the LOCAL event variable (different from the event addressed in led_task) value into the send packet
                        0);//don't wait if the queue is full, if it is then discard this send
                }
                break;
        }
        vTaskDelay(pdMS_TO_TICKS(100));//other tasks can run during this because this will be in the blocked state but the system won't be
    }
}

//Action LED
void led_task(void* pvParam){
    int event;//make space to store data received and fill it below
    while(1){
        xQueueReceive(gesture_queue, &event,//this is pointing to the address of THE LOCAL event variable, so that it can fill it with the value received during this function call (the one that was placed in the queue by the send packet)
            portMAX_DELAY);//this is added to the queue (here) as soon as the queue is formed and empty, it waits indefinitely till it becomes unblocked
        if(event == EVENT_LONG_PRESS){
            for(int n=0; n<10; n++){
                gpio_set_level(2,1);
                vTaskDelay(pdMS_TO_TICKS(100));
                gpio_set_level(2, 0);
                vTaskDelay(pdMS_TO_TICKS(100));
            }
        }else{
            gpio_set_level(2, 1);
            vTaskDelay(pdMS_TO_TICKS(1000));//these delays only block THIS task, not the others
            gpio_set_level(2,0);
        }
    }//the task already has an infinite loop so even after the conditionals happen, it will still retain its space in the queue
}

//HeartBeat Task
void heartbeat_task(void* pvParam){
    while(1){
        gpio_set_level(16, 1);
        vTaskDelay(pdMS_TO_TICKS(500));
        gpio_set_level(16, 0);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}


void app_main(){//config GPIO pins, create queue (IMPORTANT: before tasks or they may initialize before the queue and not get in there), create tasks. That's it, after that the scheduler takes over.
   //BARE METAL PROGRAMMING//
    gpio_reset_pin(2);
    gpio_set_direction(2, GPIO_MODE_OUTPUT);

    gpio_reset_pin(16);
    gpio_set_direction(16, GPIO_MODE_OUTPUT);

    gpio_reset_pin(4);
    gpio_set_direction(4, GPIO_MODE_INPUT); //this is how you tell the program that there is a button to listen to (thispin is taking input)
    gpio_pulldown_en(4);//high when pressed, low when released

    //FREERTOS PROGRAMMING//
    gesture_queue = xQueueCreate(4, sizeof(int));

    xTaskCreate(button_task, "button", 2048, NULL, 2, NULL);//if a fn doesn't have this function calling it then it isn't using FreeRTOS

    xTaskCreate(led_task, "led", 2048, NULL, 2, NULL);

    xTaskCreate(heartbeat_task, "hb", 2048, NULL, 1, NULL);

}
