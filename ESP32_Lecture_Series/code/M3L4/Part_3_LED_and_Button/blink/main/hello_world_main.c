#include<stdint.h>
#include"freertos/FreeRTOS.h"
#include"freertos/task.h"

//this is out of the box GPIO behavior, you can change how they behave but this is the default behavior in the TRM (set level, set direction, etc.)

#define REG_WRITE_M(a,v) (*((volatile uint32_t*)(a)) = (uint32_t)(v))
#define REG_READ_M(a) (*((volatile uint32_t*)(a))//there's no value to write for a read

//she is just naming the addresses to match the technical reference manual (TRM)<-----YOU MUST REFER TO THIS WHILE PROGRAMMING BARE METAL
#define IO_MUX_GPIO2_REG                0x3FF49040UL
#define GPIO_FUNC2_OUT_SEL_CFG_REG      0x3FF44538UL
#define GPIO_ENABLE_W1TS_REG            0x3FF44024UL

#define IO_MUX_GPIO0_REG                0x3FF49044UL
#define GPIO_FUNC0_OUT_SEL_CFG_REG      0x3FF44530UL
#define GPIO_ENABLE_W1TC_REG            0x3FF44028UL
#define GPIO_IN_REG                     0x3FF4403CUL

#define GPIO_OUT_W1TS_REG               0x3FF44008UL// setter
#define GPIO_OUT_W1TC_REG               0x3FF4400CUL// clear

static void gpio2_out_init(void){
    REG_WRITE_M(IO_MUX_GPIO2_REG, ((2UL<<12)|(2UL<<10)));// you have to know what the bits set, in this case 12 starts one part of the configuration (12-14) and 10 another
    REG_WRITE_M(GPIO_FUNC2_OUT_SEL_CFG_REG,((256UL)|(1UL<<10)));//enable exclusive sw control
    REG_WRITE_M(GPIO_ENABLE_W1TS_REG,(1UL<<2));//enable output drive for gpio 2

}

static void gpio0_in_init(void){
    REG_WRITE_M(IO_MUX_GPIO0_REG,((2UL<<12)|(1UL<<9)|(1UL<<3)));//12th is MCU_SEL, 9th bit is input enable, 3rd bit is an internal pullup resistor - with it active the pin sets to active HIGH when button is not pushed and low when it is
    REG_WRITE_M(GPIO_FUNC0_OUT_SEL_CFG_REG,(256UL|(1UL<<10)));//enable exclusive sw control
    REG_WRITE_M(GPIO_ENABLE_W1TC_REG,1UL<<0);//enable output drive for gpio 0, clearing the 0th bit
}

void app_main(void){
    gpio2_out_init();
    gpio0_in_init();
    REG_WRITE_M(GPIO_OUT_W1TC_REG,(1UL<<2));//drive to low before loop. ALWAYS SET OUTPUTS TO A KNOWN STATE BEFORE THE MAIN LOOP
    while (1)
    {
        //the if uses a "bitwise & filter"
        if((REG_READ_M(GPIO_IN_REG)&(1UL<<0))==0)){// if the register reads, at address GPIO_IN_REG, 0 at bit 0 then the value is 0. The mask, with a 1 at bit (leftshift) 0, is used to target the 0th bit at the address, all other bits before it are considered 0.
            // Register (GPIO_IN_REG):  ...0001 0110  (Bit 0 is 0)
            //& Bitmask  (1UL << 0):     ...0000 0001  (Only Bit 0 is 1) //get rid of everything in the line above that are in the positions of the zeros here, and keep whatever positions has a 1 here
            //---------------------------------------
             // Result:                  ...0000 0000  (Equals 0 -> if statement is TRUE)
            REG_WRITE_M(GPIO_OUT_W1TS_REG,(1UL<<2));//do this (switch/set on LED)
        }
        else{
            REG_WRITE_M(GPIO_OUT_W1TC_REG,(1UL<<2));//clear/turn off
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    
}
