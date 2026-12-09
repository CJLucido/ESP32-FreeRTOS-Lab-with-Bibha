#include"freertos/FreeRTOS.h"
#include"driver/gpio.h"
#include"hal/gpio_ll.h" //this is a better pattern and now more common than CONFIG_GPIO_CTRL_FUNC_IN_IRAM=y
//ll stands for low level and all functions with that on them will be in IRAM, not flash (so safe from crashing during NVS ops, OTA updates, and tasks pinging flash)

//if you're looking for using ISR service see P12

uint32_t last_state_seen = 0;

void IRAM_ATTR ISR(void* arg){
    //get status register value
    gpio_ll_get_intr_status(//this changes the last_state_seen status to 1, allowing the conditionals below to be true
        &GPIO, 
        esp_cpu_get_core_id(),//inline fn so compiler puts it in iram
        &last_state_seen);
    
    //disable interrupts on gpios so they can't be re-triggered during an event (servicing the interrupt)
    gpio_ll_intr_disable(&GPIO, GPIO_NUM_4);
    gpio_ll_intr_disable(&GPIO, GPIO_NUM_19);
    
    //if gpio 4 caused the firing
    if(last_state_seen & (1<<GPIO_NUM_4)){
        gpio_ll_set_level(&GPIO, GPIO_NUM_2, !(gpio_ll_get_level(&GPIO, GPIO_NUM_2)));//toggle gpio 2
    }  
    //if gpio 19 caused the firing
    if(last_state_seen & (1<<GPIO_NUM_19)){
        gpio_ll_set_level(&GPIO, GPIO_NUM_17, !(gpio_ll_get_level(&GPIO, GPIO_NUM_17)));//toggle gpio 17
    }
    gpio_ll_clear_intr_status(&GPIO, last_state_seen);//it needs to go back to 0 so that you can change it again on the next interrupt

    //these need to be enabled again
    gpio_ll_intr_enable_on_core(&GPIO, esp_cpu_get_core_id(), GPIO_NUM_4);
    gpio_ll_intr_enable_on_core(&GPIO, esp_cpu_get_core_id(), GPIO_NUM_19);
}

void app_main(){//configure the hardware and register the interrupt. This is the firmware interrupt that is called automatically on boot.
    gpio_isr_register(
        ISR,//function pointer
        NULL,// no arg given
        ESP_INTR_FLAG_LOWMED,
        NULL);//no handle

    //configure gpios, clear first
    gpio_reset_pin(GPIO_NUM_2);
    gpio_set_direction(GPIO_NUM_2, GPIO_MODE_INPUT_OUTPUT);// io - read back the current state so it can toggle to the other

    gpio_reset_pin(GPIO_NUM_17);
    gpio_set_direction(GPIO_NUM_17, GPIO_MODE_INPUT_OUTPUT);// io - read back the current state so it can toggle to the other

    gpio_reset_pin(GPIO_NUM_4);
    gpio_set_direction(GPIO_NUM_4, GPIO_MODE_INPUT);//only getting event trigger signal
    gpio_pulldown_en(GPIO_NUM_4);

    gpio_reset_pin(GPIO_NUM_19);
    gpio_set_direction(GPIO_NUM_19, GPIO_MODE_INPUT);//only getting event trigger signal
    gpio_pulldown_en(GPIO_NUM_19);

    //disable before changing the interrupt types or the peripheral will be in an inconsistent state
    gpio_intr_disable(GPIO_NUM_4);
    gpio_intr_disable(GPIO_NUM_19);

    //change the interrupt types
    gpio_set_intr_type(GPIO_NUM_4, GPIO_INTR_ANYEDGE);//change on any edge (rising or falling, to high or to low)
    gpio_set_intr_type(GPIO_NUM_19, GPIO_INTR_ANYEDGE);

    //re-enable them
    gpio_intr_enable(GPIO_NUM_4);
    gpio_intr_enable(GPIO_NUM_19);
}
