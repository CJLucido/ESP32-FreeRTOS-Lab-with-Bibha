#include"freertos/FreeRTOS.h"
#include"driver/gpio.h"
//any change on pin 4 will change the value on pin 2


void ISR(void* arg){//never calls delay, doesn't check which pin called it either. If anything slow is added, keep in mind that it stalls the whole system! This should always handle fast things!
    //disable gpio4 interrupt, so it doesn't trigger the pin while we are handling an interrupt event
    gpio_intr_disable(GPIO_NUM_4);
    gpio_set_level(GPIO_NUM_2, !(gpio_get_level(GPIO_NUM_2)));//response to event, read current level of gpio2 and write back the opposite
    gpio_intr_enable(GPIO_NUM_4);//re-enable gpio 4 so that this entire event can be triggered again
}

void app_main(){
    gpio_isr_register(ISR,NULL, ESP_INTR_FLAG_LOWMED,NULL);
    gpio_reset_pin(GPIO_NUM_2);//clear default state before configuring it
    gpio_set_direction(GPIO_NUM_2, GPIO_MODE_INPUT_OUTPUT);// io lets us read back the level we just wrote (this is for the LED)

    gpio_reset_pin(GPIO_NUM_4);//clear default state before configuring it
    gpio_set_direction(GPIO_NUM_4, GPIO_MODE_INPUT);//input because its the interrupt source (indicates event)
    gpio_pulldown_en(GPIO_NUM_4);//normal state 0 when nothing is driving it (so on press, rising edge, it triggers and does the opposite, and on release, falling edge, it triggers and goes back to 0. see GPIO_INTR_ANYEDGE)

    gpio_intr_disable(GPIO_NUM_4);//keep it disabled while finishing its configuration
    gpio_set_intr_type(GPIO_NUM_4, GPIO_INTR_ANYEDGE);//the interrupt fires on both rising and falling edges

    gpio_intr_enable(GPIO_NUM_4);//finishes the configuration
}
