// This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
// The MIT License (MIT)
// Copyright (c) 2026 N7 Space sp. z o.o.
//
// ARM Cortex-M3 startup code

#include <stdint.h>
#include <string.h>

extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

extern int main(void);

#define SYS_EXIT 0x18

static void semihosting_exit(int status)
{
    uint32_t block[2];
    block[0] = 0x20026; // ADP_Stopped_ApplicationExit
    block[1] = status;  // exit code

    __asm__ volatile(
        "mov r0, %[cmd]\n"
        "mov r1, %[arg]\n"
        "bkpt 0xAB\n"
        :
        : [cmd] "r"(SYS_EXIT),
          [arg] "r"(block)
        : "r0", "r1");
}

void Reset_Handler(void);
void Default_Handler(void);

// Weak aliases for interrupt handlers
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

// Vector table
__attribute__((section(".isr_vector")))
const uint32_t vector_table[] = {
    (uint32_t)&_estack,           // Initial stack pointer
    (uint32_t)Reset_Handler,      // Reset handler
    (uint32_t)NMI_Handler,        // NMI handler
    (uint32_t)HardFault_Handler,  // Hard fault handler
    (uint32_t)MemManage_Handler,  // Memory management fault
    (uint32_t)BusFault_Handler,   // Bus fault handler
    (uint32_t)UsageFault_Handler, // Usage fault handler
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    (uint32_t)SVC_Handler,        // SVC handler
    (uint32_t)DebugMon_Handler,   // Debug monitor handler
    0,                            // Reserved
    (uint32_t)PendSV_Handler,     // PendSV handler
    (uint32_t)SysTick_Handler,    // SysTick handler
    // External interrupts would go here
};

void Reset_Handler(void) {
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    const int status = main();

    semihosting_exit(status);

    while (1) {
    }
}

void Default_Handler(void) {
    semihosting_exit(-1);
    while (1) {
    }
}