#include<stdio.h>
#include<freertos/FreeRTOS.h>
#include<freertos/task.h>
#include<freertos/timers.h>

TimerHandle_t xAutoReloadTimer = NULL;
TimerHandle_t xOneShotTimer = NULL;
uint8_t uCounter = 0;

void prvCallBack(TimerHandle_t xTimer){
    TickType_t xNow;
    xNow = xTaskGetTickCount();
    if(xTimer == xAutoReloadTimer){//we know xTimer has the same type as the Auto and Oneshot (above), so we can compare it to what they have on them after they are created (below)
        vTimerSetTimerID(xAutoReloadTimer, &uCounter);//changing the id to the counter value so we know when to stop it (here how many times it ran)
        if(*(uint32_t*)pvTimerGetTimerID(xAutoReloadTimer) <= 5){
            printf("The autoReload timer with ID %d is executing after %ld ticks\n",uCounter, xNow);
        }else{
            xTimerStop(xTimer, 0);//set to 0 to not wait to stop it
        }
        uCounter++;
    }
    if(xTimer == xOneShotTimer){
        printf("The One Shot Timer is executing at %ld\n", xNow);
    }

}
void app_main(void){
    uint8_t timer1ID = 1;
    uint8_t timer2ID = 2;
    BaseType_t xTimer1Started, xTimer2Started;

    xAutoReloadTimer = xTimerCreate("Timer1 AutoReload", pdMS_TO_TICKS(1000), pdTRUE,//true that it is an auto timer
        (void*)&(timer1ID),//why cast this address to void? so it can store any type of identifier or pointer you choose to associate with the timer. In C, a void* is a "typeless" pointer—it holds a memory address without caring what kind of data lives at that address
        prvCallBack);
    xOneShotTimer = xTimerCreate("Timer2 OneShotTimer", pdMS_TO_TICKS(2000), pdFALSE, (void*)&(timer2ID), prvCallBack);

    if((xAutoReloadTimer != NULL) && (xOneShotTimer != NULL)){
        xTimer1Started = xTimerStart(xAutoReloadTimer, 0);
        xTimer2Started = xTimerStart(xOneShotTimer, 0);
    }

}
