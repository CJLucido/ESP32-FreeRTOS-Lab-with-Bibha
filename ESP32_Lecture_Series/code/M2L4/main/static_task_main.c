#include<stdio.h>
#include<freertos/FreeRTOS.h>
#include<freertos/task.h>
//for some reason she had to uncheck the config USE IDLE HOOK to run this one, probably because there just isn't an idle function and the OS will still look for one
#define STACK_SIZE 2048 
//memory allocated at compile time, not from the heap. This has limited use cases (deterministic systems like medical and automotive use), while ESP32 has many forms of dynamic allocation from the heap, like TCB
//static is useful when there is little or no heap available on the hardware or if strict safety certifications are needed^^^
//"because dynamic allocation (xTaskCreate) pulls from a shared heap that can fragment or run dry during operation, standards like ISO 26262 (automotive) and IEC 62304 (medical) strictly avoid dynamic memory after startup. With xTaskCreateStatic, you pre-allocate the task's stack and Task Control Block (TCB) in fixed RAM arrays at compile time."

static StackType_t task_stack[STACK_SIZE]; //2KB
static StaticTask_t task_tcb;//TCB is usually hidden by FreeRTOS but it is what actually has all the metadata and is what is moved from the stack through the scheduler to the running state
//TCB is created at the same time as the Task's stack, every task has one

void static_task (void* pvParameteras){
    for(;;){
        printf("Static task running\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void){
    xTaskCreateStaticPinnedToCore(static_task,"STATIC_TASK", STACK_SIZE, NULL,1,task_stack, &task_tcb,1);
}

//Example 1 ABS sensor
// #include "FreeRTOS.h"
// #include "task.h"

// #define ABS_STACK_SIZE 256

// // 1. Pre-allocate TCB and Stack in fixed RAM at compile time
// StaticTask_t xAbsTaskBuffer;
// StackType_t xAbsStack[ ABS_STACK_SIZE ];

// void vAbsMonitorTask( void *pvParameters ) {
//     TickType_t xLastWakeTime = xTaskGetTickCount();
//     const TickType_t xFrequency = pdMS_TO_TICKS( 5 ); // 5ms deterministic loop

//     for( ;; ) {
//         // Read wheel speed sensors & check for sudden deceleration (lockup)
//         // Modulate brake hydraulic pressure if slip is detected
        
//         vTaskDelayUntil( &xLastWakeTime, xFrequency );
//     }
// }

// void vInitSafetyTasks( void ) {
//     // 2. Create the task using the pre-allocated buffers (no heap used)
//     xTaskCreateStatic(
//         vAbsMonitorTask,       // Task function
//         "ABS_Monitor",         // Name for debugging
//         ABS_STACK_SIZE,        // Stack size in words
//         NULL,                  // Parameters
//         configMAX_PRIORITIES - 1, // Highest priority
//         xAbsStack,             // Pre-allocated stack array
//         &xAbsTaskBuffer        // Pre-allocated TCB struct
//     );
// }


//Example 2 Medical
// #define PUMP_STACK_SIZE 512

// StaticTask_t xPumpTaskBuffer;
// StackType_t xPumpStack[ PUMP_STACK_SIZE ];

// void vInsulinDeliveryTask( void *pvParameters ) {
//     for( ;; ) {
//         // Wait for scheduled dose trigger or bolus command
//         // Step motor a precise number of pulses
//         // Verify occlusion sensor feedback
//         vTaskDelay( pdMS_TO_TICKS( 100 ) );
//     }
// }

// void vStartMedicalSystem( void ) {
//     xTaskCreateStatic(
//         vInsulinDeliveryTask,
//         "Pump_Ctrl",
//         PUMP_STACK_SIZE,
//         NULL,
//         4,
//         xPumpStack,
//         &xPumpTaskBuffer
//     );
// }
