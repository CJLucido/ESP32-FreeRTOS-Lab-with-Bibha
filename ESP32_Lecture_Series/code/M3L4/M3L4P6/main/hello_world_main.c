#include"freertos/FreeRTOS.h"
#include"freertos/task.h"
#include"driver/gpio.h"

//THIS tick approach is THE STANDARD for firmware/embedded programming even if you don't have RTOS!!!

void app_main(){
    gpio_reset_pin(2);// btn pressed pin (flash or alarm/flashing). not actually dependent on the btn state directly but what happens after it during the loop
    gpio_set_direction(2, GPIO_MODE_OUTPUT);

    gpio_reset_pin(16);//heartbeat led pin
    gpio_set_direction(16,GPIO_MODE_OUTPUT);

    gpio_reset_pin(4);//the btn input pin
    gpio_set_direction(4, GPIO_MODE_INPUT);
    gpio_pulldown_en(4);

    //Button FSM
    int state = 0; //0-NOT PRESSED, 1-PRESSED 
    int holdTIcks = 0;

    //Heart beat LED FSM Pin 16
    int hbState = 0; //0- OFF, 1-ON
    int hbTicks = 0; 

    //Action LED Pin 2 LED FSM
    int ledState = 0; //0-IDLE, 1-BLINKING, 2-GLOWING
    int ledTicks = 0;
    int led2state = 0;//tracks current physical on/off state and toggles it

    while(1){//infinite loop - updates all 3 pins states on every pass (finite state machine,FSM)
        int i = gpio_get_level(4);
        //Button FSM
        switch(state){// PREVIOUS state value 0 (from last loop)
            case 0:
                if(i == 1){
                    state = 1;//update it if the btn is pressed
                    holdTIcks = 0;
                }
                break;
            case 1:// PREVIOUS state value 1 (from last loop)
                if(i == 1){//it was 1 last time and it still is so it is a longer press
                    holdTIcks++;//accumulate ticks (to decide whether you need alarm pattern)
                }else{//it was 1 last time but now it isn't so check the holdTicks amount
                    state = 0;
                    if(holdTIcks>=20){
                        ledState = 1;
                        ledTicks = 0;
                        gpio_set_level(2,1);
                        led2state = 1;
                    }
                    else{
                        ledState = 2;
                        ledTicks = 0;
                        gpio_set_level(2,1);
                        led2state = 1;
                    }
                }
                break;
        }

        //Action LED FSM, that this is separate keeps the led state non-blocking! so things won't break (idle task can perform)
        switch(ledState){
            case 0://idle can happen here
                break;
            case 1:
                led2state = !led2state;//flip the led state (led2state)
                ledTicks++;
                gpio_set_level(2,led2state);//write that state to the pin
                if(ledTicks>=20){
                    gpio_set_level(2,0);
                    led2state=0;
                    ledState =0; //ledState remained 1 until here so we need led2state to flip 20x (updating ledTicks) before we can exit this subroutine. This is why we can blink(10x) here without an explicit loop
                }
                break;
            case 2://fixed typo
                ledTicks++;
                if(ledTicks>=10){
                    gpio_set_level(2,0);
                    led2state =0;
                    ledState =0;
                }
                break;
        }

        //Heart Beat Block
        hbTicks++;
        if(hbTicks>=5){//reset every 5 laps/loops
            hbTicks=0;
            hbState = !hbState;//flip heartbeat state
            gpio_set_level(16,hbState);
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
