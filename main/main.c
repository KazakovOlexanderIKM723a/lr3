#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"


#define ADDR_RTC_SLOW_MEM       0x50000000
#define ADDR_RTC_CNTL_BASE      0x3ff48000
#define ADDR_RTC_CNTL_STATE0    (ADDR_RTC_CNTL_BASE + 0x0018)
#define ADDR_RTC_CNTL_TIMER     (ADDR_RTC_CNTL_BASE + 0x0048)
#define ADDR_SENS_BASE          0x3ff48800
#define ADDR_SENS_START_FORCE   (ADDR_SENS_BASE + 0x00f4)


#define ULP_TIMER_EN_BIT        (1U << 31)


extern const uint8_t ulp_main_bin_start[] asm("_binary_ulp_sum_bin_start");
extern const uint8_t ulp_main_bin_end[]   asm("_binary_ulp_sum_bin_end");


void write_reg(uint32_t addr, uint32_t val) {
    volatile uint32_t *reg = (volatile uint32_t *)addr;
    *reg = val;
}

uint32_t read_reg(uint32_t addr) {
    volatile uint32_t *reg = (volatile uint32_t *)addr;
    return *reg;
}


void start_ulp_hardcoded() {
    printf("1. Copying binary to RTC memory...\n");
    volatile uint32_t* rtc_mem = (uint32_t*)ADDR_RTC_SLOW_MEM;
    const uint32_t* src = (const uint32_t*)ulp_main_bin_start;
    size_t size_bytes = ulp_main_bin_end - ulp_main_bin_start;
    
   
    for(int i=0; i<256; i++) rtc_mem[i] = 0;

    
    for (size_t i = 0; i < size_bytes / 4; i++) {
        rtc_mem[i] = src[i];
    }

    printf("2. Setting up Timer...\n");
    
    write_reg(ADDR_RTC_CNTL_TIMER, 100);

    
    write_reg(ADDR_SENS_START_FORCE, 0); 

    printf("3. Triggering ULP...\n");
    
    uint32_t val = read_reg(ADDR_RTC_CNTL_STATE0);
    
   
    val &= ~ULP_TIMER_EN_BIT;
    write_reg(ADDR_RTC_CNTL_STATE0, val);
    
    
    val |= ULP_TIMER_EN_BIT;
    write_reg(ADDR_RTC_CNTL_STATE0, val);
}

void app_main(void) {
    printf("--- NUCLEAR MANUAL START ---\n");

    start_ulp_hardcoded();

    printf("ULP enabled via raw registers. Waiting...\n");
    vTaskDelay(500 / portTICK_PERIOD_MS);

    volatile uint32_t *rtc_mem = (uint32_t*)ADDR_RTC_SLOW_MEM;

    printf("\n--- RESULTS ---\n");
    
    printf("ADD [100]: %lu (Expected: 60)\n", (unsigned long)rtc_mem[100]);
    printf("SUB [101]: %lu (Expected: 40)\n", (unsigned long)rtc_mem[101]);
    printf("LSH [102]: %lu (Expected: 100)\n", (unsigned long)rtc_mem[102]);
    printf("RSH [103]: %lu (Expected: 25)\n", (unsigned long)rtc_mem[103]);
    printf("AND [104]: %lu (Expected: 2)\n", (unsigned long)rtc_mem[104]);
    printf("OR  [105]: %lu (Expected: 58)\n", (unsigned long)rtc_mem[105]);
}