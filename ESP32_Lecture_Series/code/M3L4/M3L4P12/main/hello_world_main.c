#include"freertos/FreeRTOS.h"
#include"driver/gpio.h"
#include"hal/gpio_ll.h"

void IRAM_ATTR ISR4(void* arg){//IRAM attribute ensures use of Internal RAM and not flash memory, so even when flash cache is disabled this will run
    gpio_ll_intr_disable(&GPIO, GPIO_NUM_19);//remember that 19 should be disabled before this one (pin 4) so that it can't interrupt this process on pin 4
    gpio_ll_intr_disable(&GPIO, GPIO_NUM_4);
    gpio_ll_set_level(&GPIO, GPIO_NUM_2, 1);//gpio 4 turns it on
    gpio_ll_intr_enable_on_core(&GPIO, esp_cpu_get_core_id(), GPIO_NUM_19);//seems like this should also happen after enabling pin 4 for the same reason
    gpio_ll_intr_enable_on_core(&GPIO, esp_cpu_get_core_id(), GPIO_NUM_4);
}

void IRAM_ATTR ISR19(void* arg){
    gpio_ll_intr_disable(&GPIO, GPIO_NUM_4);//remember that 4 should be disabled before this one (pin 19) so that it can't interrupt this process on pin 19
    gpio_ll_intr_disable(&GPIO, GPIO_NUM_19);
    gpio_ll_set_level(&GPIO, GPIO_NUM_2, 0);//gpio 19 turns it off (same led, different buttons)
    gpio_ll_intr_enable_on_core(&GPIO, esp_cpu_get_core_id(),//remeber ESP32 has multiple cores
        GPIO_NUM_4);//seems like this should also happen after enabling pin 19 for the same reason
    gpio_ll_intr_enable_on_core(&GPIO, esp_cpu_get_core_id(), GPIO_NUM_19);
}

void app_main(){
    gpio_install_isr_service(ESP_INTR_FLAG_LOWMED | ESP_INTR_FLAG_IRAM);//use ISR service, and bitwise OR (combined flags e.g., 0001 and 0010, so 0011) : ESP_INTR_FLAG_LOWMED means make it low medium priority, ESP_INTR_FLAG_IRAM installs the ISR dispatcher with medium interrupt priority AND enables IRAM safe interrupt allocation 
    gpio_reset_pin(GPIO_NUM_2);
    gpio_set_direction(GPIO_NUM_2, GPIO_MODE_OUTPUT);

    gpio_reset_pin(GPIO_NUM_4);
    gpio_set_direction(GPIO_NUM_4, GPIO_MODE_INPUT);
    gpio_pulldown_en(GPIO_NUM_4);
    gpio_intr_disable(GPIO_NUM_4);//keep it disabled till config complete
    gpio_set_intr_type(GPIO_NUM_4, GPIO_INTR_ANYEDGE);
    gpio_isr_handler_add(GPIO_NUM_4, ISR4, NULL);//register ISR with the GPIO pin through the interrupt dispatcher

    gpio_reset_pin(GPIO_NUM_19);
    gpio_set_direction(GPIO_NUM_19, GPIO_MODE_INPUT);
    gpio_pulldown_en(GPIO_NUM_19);
    gpio_intr_disable(GPIO_NUM_19);//keep it disabled till config complete
    gpio_set_intr_type(GPIO_NUM_19, GPIO_INTR_ANYEDGE);
    gpio_isr_handler_add(GPIO_NUM_19, ISR19, NULL);//register ISR with the GPIO pin through the interrupt dispatcher

    gpio_intr_enable(GPIO_NUM_4);//config complete
    gpio_intr_enable(GPIO_NUM_19);//config complete


    //This entire section below isn't needed for the buttons to work, it is just to show how to incorporate removal or uninstall
    vTaskDelay(pdMS_TO_TICKS(60000));//make buttons work for one minute before removing the ability from the user
    gpio_intr_disable(GPIO_NUM_19);//disabled pins can be re-enabled. ALSO, it is good to disable before and remove or uninstall action!
    //gpio_isr_handler_remove(GPIO_NUM_19);//this would remove this interrupt and the button connected to pin 19 would no longer work but the program won't crash. Unsure if removed one's can be restarted during runtime, if so you'd have to do the whole config again
    gpio_intr_disable(GPIO_NUM_4);//disabled pins can be re-enabled
    gpio_uninstall_isr_service();//tear the whole ISR service down (free all pins). Won't crash system but generally not used during runtime (so when is it?)

}
