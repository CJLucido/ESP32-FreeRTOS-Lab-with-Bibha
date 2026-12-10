#include<stdio.h>
#include"freertos/FreeRTOS.h"
#include"driver/gpio.h"
#include "esp_rom_sys.h" //gives us esp_rom_delay_us

//showing race condition, not the fix using a queue which is in main_2.c

volatile uint32_t counter = 0;
volatile uint32_t main_tries = 0;//how many times the main loop tried to implement the main driver
volatile uint32_t isr_tries = 0;// counts the interrupt attempts

void IRAM_ATTR ISR(void* arg){//when btn pressed or released (so if you press it 4x then this will run 8x), can run even when flash cache is busy
    gpio_intr_disable(4);//avoid the bounce from a mechanical button (too many signals would have been input otherwise)
    counter++;
    isr_tries++;
    gpio_intr_enable(4);//let's us catch the next press
}

void app_main(){
    gpio_isr_register(ISR, NULL, ESP_INTR_FLAG_LOWMED, NULL);//register our handler as an interrupt serivce routine and give it a priority
    gpio_reset_pin(4);
    gpio_set_direction(4, GPIO_MODE_INPUT);
    gpio_pulldown_en(4);

    gpio_intr_disable(4);
    gpio_set_intr_type(4, GPIO_INTR_ANYEDGE);
    gpio_intr_enable(4);//complete gpio 4 config

    while(main_tries<2000000){//this gives the btn a good chance of hitting the vulnerable part of the code. 
        uint32_t temp = counter;
        esp_rom_delay_us(5);//wait for 5ms (increase gap between read and write)
        temp++;
        counter = temp;//race condition - even though the isr performs a count, its value is lost because the isr performed during the delay but then the program cam back into this loop to get this temp value
        main_tries++;
    }
    uint32_t expected = main_tries + isr_tries;//the value if nothing was lost
    printf("Main Tries: %lu\n", main_tries);
    printf("ISR_Tries: %lu\n", isr_tries);

    printf("Expected Value: %lu\n", expected);
    printf("Actual Value: %lu\n", counter);

    printf("Loss: %lu\n", expected - counter);
}
