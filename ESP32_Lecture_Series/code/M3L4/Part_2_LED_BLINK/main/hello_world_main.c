//https://www.youtube.com/watch?v=lmBRnESvWh4&list=PL0i71z_W9WJZwCvYZVwJ1sx447iE_W6BY&index=49
//lesson 50, What Your ESP32 GPIO Code Is Hiding | Bare-Metal Register Level (M3L4P2)
//need to watch the 5 before it on the hardware specifics before doing the UART ones and the first 6 should be watched last when adding the sw to your computer

#include <stdint.h>//needed for register writes
#include "freertos/FreeRTOS.h"//only using freeRTOS for delay functions here
#include "freertos/task.h"
//address, value. This is the entire hardware access line. Assign the pointer of the volatile uint pointer of the address to the value
#define REG_WRITE_M(a,v)  (*((volatile uint32_t*)(a)) = (uint32_t)(v))
// ── Addresses from TRM document(Technical Reference Manual) v5.7 Table 6.12-1 and Table 6.12-2 ─────────────
//reg is short for register
//input output mux? gpio pin 2 register
//IO_MUX (Input/Output Multiplexer) is a hardware block on a microcontroller or chip that lets software pick which internal signal or function connects to a physical pin.
//Instead of locking every pin to a single fixed job, the IO_MUX acts like a switchboard so one physical pin can serve different roles at different times
#define IO_MUX_GPIO2_REG     0x3FF49040UL  // TRM Table 6.12-2, note that UL (unsigned long) was appended to the end: Prevents signed overflow, Safe bitwise operations (predictable, never undefined), Pointer casting (clean matching)
#define GPIO_FUNC2_OUT_SEL   0x3FF44538UL  // 0x3FF44530+4*2, §6.12.1
#define GPIO_ENABLE_W1TS_REG 0x3FF44024UL  // TRM Table 6.12-1
#define GPIO_OUT_W1TS_REG    0x3FF44008UL  // TRM Table 6.12-1
#define GPIO_OUT_W1TC_REG    0x3FF4400CUL  // TRM Table 6.12-1


//this is bare metal programming (besides the delay)
static void gpio2_output_init(void) {
    // Step 1: IO MUX — MCU_SEL=2 (GPIO Matrix), FUN_DRV=2
    REG_WRITE_M(IO_MUX_GPIO2_REG, (2UL<<12)|(2UL<<10));//single write does not allow for a race condition(?). It definitely overwrites all other bits to 0. (2UL<<12)|(2UL<<10) is writing the value 2 two places(starting at the 12th and 10th bits) in the same register
    //2UL << 12 (Bits 14–12): Takes the unsigned long value 2 (binary 010) and shifts it left by 12 positions. On the ESP32 IO_MUX register, this sets the MCU_SEL field to 2 (Function 2, which routes GPIO2 to the GPIO matrix).
    //2UL << 10 (Bits 11–10): Shifts the value 2 (binary 10) left by 10 positions. On the ESP32 IO_MUX register, this sets the FUN_DRV field to 2 (medium drive strength, ~20 mA).
    //(Bitwise OR): Combines both shifted values into a single 32-bit mask (0x00002800) so REG_WRITE_M writes both settings to the register in one operation.

    // Step 2: OUT_SEL=256 -> GPIO_OUT_REG drives pin; OEN_SEL=1 //oen_sel is output enable select. FUNC 2 means on pin 2
    //setup as control by software
    REG_WRITE_M(GPIO_FUNC2_OUT_SEL, 256UL|(1UL<<10));//routes GPIO 2 as a standard software-controlled (rather than hardward peripheral controlled) output pin before you toggle it
    // Step 3: Enable output for GPIO2 (atomic W1TS) // TS (to set) and TC (to clear) registers are atomic so they don't allow for race conditions either
    REG_WRITE_M(GPIO_ENABLE_W1TS_REG, 1UL<<2);//enables it to be turned it on -  it turns on GPIO 2's output driver (sets the pin direction to OUTPUT) so it is physically capable of pushing voltage out
}
void app_main(void) {
    gpio2_output_init();
    while (1) {
        //two separate trigger addresses that both connect to the same physical pin (GPIO 2). So even though they are both changing bit 2, it's bit 2 of 2 different addresses, each address configured to do affect hardware differently when changed
        //turns it on
        REG_WRITE_M(GPIO_OUT_W1TS_REG, 1UL<<2); // HIGH — LED ON (TS)
        vTaskDelay(pdMS_TO_TICKS(500));

        //turns it off
        REG_WRITE_M(GPIO_OUT_W1TC_REG, 1UL<<2); // LOW  — LED OFF (TC)
        vTaskDelay(pdMS_TO_TICKS(500));
        
}
}
