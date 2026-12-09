#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
#include"driver/gpio.h"
//all of this uses gpio lib except the delay
//PROBLEM if you don't use the delay: the loop is nonstop but the input is external and causes it to reset (reboots the whole cpu)
void app_main(){
    gpio_reset_pin(2);
    gpio_set_direction(2,GPIO_MODE_OUTPUT);

    gpio_reset_pin(4);
    gpio_set_direction(4,GPIO_MODE_INPUT);
    gpio_pulldown_en(4);//pulldown enable, goes to gnd when up rather than the opposite (pullup). here "active HIGH logic" rather than "active LOW logic"

    while(1){
        if(gpio_get_level(4)){//if pressed down (so HIGH)
            gpio_set_level(2,1);
        }else{
            gpio_set_level(2,0);
        }
        vTaskDelay(pdMS_TO_TICKS(10));//the idle task has time to free the watchdog (reset the Task Watchdog Timer (TWDT)) and so the system stays alive after external input
        //the watchdog timer reset proves to the system that the program isn't frozen
        //without the delay, the higher priority tasks in the loop preempt the idle task for 5 second or longer, this timeout will trigger a panic reboot
        //the idle task doesn't need 5 seconds to reset the watchdog, here 10ms is fine
    }

}
