#include <stdint.h>

/* Forward declarations */
void Reset_Handler(void);
extern uint32_t _estack;

/* Semihosting call numbers */
#define SYS_WRITE0 0x04
#define SYS_EXIT   0x18

static void semihost_write0(const char *str)
{
    __asm__ volatile (
        "mov r0, %[cmd]\n"
        "mov r1, %[msg]\n"
        "bkpt 0xAB\n"
        :
        : [cmd] "r" (SYS_WRITE0),
          [msg] "r" (str)
        : "r0", "r1"
    );
}

#define SYS_EXIT 0x18

static void semihost_exit(int status)
{
    uint32_t block[2];
    block[0] = 0x20026;   // ADP_Stopped_ApplicationExit
    block[1] = status;    // exit code

    __asm__ volatile (
        "mov r0, %[cmd]\n"
        "mov r1, %[arg]\n"
        "bkpt 0xAB\n"
        :
        : [cmd] "r" (SYS_EXIT),
          [arg] "r" (block)
        : "r0", "r1"
    );
}

/* Vector table */
__attribute__((section(".isr_vector")))
const uint32_t vector_table[] = {
    (uint32_t)&_estack,
    (uint32_t)Reset_Handler,
};

void Reset_Handler(void)
{
    semihost_write0("Hello from Cortex-M using semihosting!\n");

    semihost_exit(0);

    while (1);
}