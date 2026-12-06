#include<stdio.h>
#include<freertos/FreeRTOS.h>
#include<freertos/task.h>
#include<freertos/timers.h>

TimerHandle_t xAutoReloadTimer = NULL;
uint8_t uCounter = 1;

void prvCallBack(TimerHandle_t xtimer){
    TickType_t xNow;
    xNow = xTaskGetTickCount();
    xTimerChangePeriod(xtimer, pdMS_TO_TICKS(uCounter*1000),//on the second pass it takes 2 seconds (counter value times the original 1 second)
        0);
    printf("The auto Reload timer period is %ld and is executing at %ld\n", pdMS_TO_TICKS(uCounter*1000),  xNow);
    uCounter++;//making the period longer

}

void app_main(void){
    BaseType_t xTimerStarted;
    xAutoReloadTimer = xTimerCreate("Timer1 AutoReload Timer", pdMS_TO_TICKS(1000),//why is it only taking 100 ticks to run the first timer if each tick is a millisecond?pdMS_TO_TICKS(1000) evaluates to 100 ticks (1 second) because configTICK_RATE_HZ is set to 100 (100 Hz = 10 ms per tick) rather than 1000 (1 ms per tick)
        pdTRUE, 0, prvCallBack);
    if(xAutoReloadTimer != NULL){
        xTimerStarted = xTimerStart(xAutoReloadTimer, 0);
    }
}
