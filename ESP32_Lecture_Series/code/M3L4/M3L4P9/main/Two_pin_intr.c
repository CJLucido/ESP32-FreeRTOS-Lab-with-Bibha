#include"freertos/FreeRTOS.h"
#include"driver/gpio.h"

//see hello world main also for more detail about the foundation pattern here

//DANGER this doesn't demonstrate how to have 2 different gpio interrupt pins give specific values to separate pins (like 16 giving a value to 1 and 4 giving a value to 2)
//for that see a later lecture directory

//DANGER there's no regular task calls, NVS operation, nor OTA update that happens here so the ISR doesn't have to be IRAM because it isn't competing for flash memory. If it was competing then there would be a system crash!
//NVS (Non-Volatile Storage) is a flash-based key-value storage system for saving small pieces of persistent data across power cycles, while OTA (Over-The-Air) is a mechanism for updating device firmware wirelessly or remotely without a wired connection

void ISR(void* arg){// NOTE we don't write a second function to handle gpio 16 separately. Now a change on EITHER pin will change the value of pin 2
    //disable gpio4 interrupt
    gpio_intr_disable(GPIO_NUM_4);
    gpio_intr_disable(GPIO_NUM_16);
    gpio_set_level(GPIO_NUM_2, !(gpio_get_level(GPIO_NUM_2)));
    gpio_intr_enable(GPIO_NUM_4);
    gpio_intr_enable(GPIO_NUM_16);
}

void app_main(){
    gpio_isr_register(ISR,NULL, ESP_INTR_FLAG_LOWMED,NULL);
    gpio_reset_pin(GPIO_NUM_2);
    gpio_set_direction(GPIO_NUM_2, GPIO_MODE_INPUT_OUTPUT);

    gpio_reset_pin(GPIO_NUM_16);
    gpio_set_direction(GPIO_NUM_16, GPIO_MODE_INPUT);
    gpio_pulldown_en(GPIO_NUM_16);

    
    gpio_reset_pin(GPIO_NUM_4);
    gpio_set_direction(GPIO_NUM_4, GPIO_MODE_INPUT);
    gpio_pulldown_en(GPIO_NUM_4);

    gpio_intr_disable(GPIO_NUM_4);
    gpio_intr_disable(GPIO_NUM_16);
    gpio_set_intr_type(GPIO_NUM_4, GPIO_INTR_ANYEDGE);
    gpio_set_intr_type(GPIO_NUM_16, GPIO_INTR_ANYEDGE);

    gpio_intr_enable(GPIO_NUM_4);
    gpio_intr_enable(GPIO_NUM_16);
}
