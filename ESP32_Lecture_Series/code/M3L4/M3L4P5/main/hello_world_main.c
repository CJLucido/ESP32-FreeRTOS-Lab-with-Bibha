#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
#include"driver/gpio.h"

void app_main(){
    gpio_reset_pin(2);
    gpio_set_direction(2,GPIO_MODE_OUTPUT);

    gpio_reset_pin(4);
    gpio_set_direction(4,GPIO_MODE_INPUT);
    gpio_pulldown_en(4);

    while(1){//DANGER this whole thing depends on order, we never start the second while (nor get past it) unless the btn is pressed. Depending on the order like this doesn't work if more than 1 task needs to run simultaneously.
        while(gpio_get_level(4)==0){
            vTaskDelay(pdMS_TO_TICKS(10));
        }//wait for the press
        vTaskDelay(pdMS_TO_TICKS(10));

        int heldTicks = 0;

        while(gpio_get_level(4)==1){
            vTaskDelay(pdMS_TO_TICKS(100)); //delay for the tick equivalent of 100ms (At 100 Hz which is default (1 tick = 10 ms)	At 1000 Hz (1 tick = 1 ms), here it's 10 ticks)
            heldTicks++;
        }//wait for release

        if(heldTicks>20){ // long press
            for(int n =0; n<10; n++){ //flashes 10 times (100ms on then 100ms off)
                gpio_set_level(2,1);
                vTaskDelay(pdMS_TO_TICKS(100)); // delay for the tick equivalent of 100ms (10 ticks)
                gpio_set_level(2,0);
                vTaskDelay(pdMS_TO_TICKS(100));
            }
        } else{ // short press
            gpio_set_level(2,1); //flashes just once
            vTaskDelay(pdMS_TO_TICKS(1000)); // delay for the tick equivalent of 1 second, 1000 ms (100 ticks)
            gpio_set_level(2,0);
        }
    }    
}


//// The following would work on the btn sometimes. The bouncing electrical signal from the physical properties of the connections and things may pull the signal low intermittently thereby giving inconsistent results.

    // while(1){
    //     while(gpio_get_level(4)==0){ //this would be the default state
    //         vTaskDelay(pdMS_TO_TICKS(10));
    //     }//wait for the press
    // 

    //     while(gpio_get_level(4)==1){ // but it can never get past this part of the protocol without a btn press
    //         vTaskDelay(pdMS_TO_TICKS(100));
    //     }//wait for release


    //      gpio_set_level(2,1); // so the LED is never set to high here unless the gpio is set to 1 (HIGH)
    //      vTaskDelay(pdMS_TO_TICKS(100));
    //      gpio_set_level(2,0);
