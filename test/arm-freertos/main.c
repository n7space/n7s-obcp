/* This file is part of N7S OBCP project, https://github.com/n7space/n7s-obcp
 * The MIT License (MIT)
 * Copyright (c) 2026 N7 Space sp. z o.o.
 *
 * FreeRTOS demo showing MicroPython integration with obcppackets
 *
 * Architecture:
 *   IN Task -> Channel 0 -> MicroPython (*2) -> Channel 1 -> OUT Task
 */

/**
 * TODO
 * This is a temporary test
 * The aim is to have a starting point when implementing
 * support for concurrently running OBCPs
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "port/micropython_embed.h"
#include "../mocks/channels.h"
#include "obcpengine.h"
#include "py/mpstate.h"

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

/* Semihosting support */
extern void initialise_monitor_handles(void);

/* Channel definitions */
#define CHANNEL_IN 0  /* C -> MicroPython */
#define CHANNEL_OUT 1 /* MicroPython -> C */

#define NUM_VALUES 10

/* MicroPython heap */
static char mp_heap[16 * 1024];

/* Printf mutex for thread-safe output */
static SemaphoreHandle_t xPrintMutex = NULL;

static void safe_printf(const char *fmt, ...)
{
    va_list args;
    if (xPrintMutex != NULL)
    {
        xSemaphoreTake(xPrintMutex, portMAX_DELAY);
    }
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    if (xPrintMutex != NULL)
    {
        xSemaphoreGive(xPrintMutex);
    }
}

static const char *mp_script =
    "import obcppackets\n"
    "count = 0\n"
    "while count < 10:\n"
    "    data = obcppackets.receivepacket(0, 100)\n"
    "    if data:\n"
    "        value = data[0] | (data[1] << 8) | (data[2] << 16) | (data[3] << 24)\n"
    "        result = value * 2\n"
    "        out = bytes([result & 0xFF, (result >> 8) & 0xFF, (result >> 16) & 0xFF, (result >> 24) & 0xFF])\n"
    "        obcppackets.sendpacket(1, out)\n"
    "        count += 1\n";

/* Task handles */
TaskHandle_t xInTaskHandle = NULL;
TaskHandle_t xMpyTaskHandle = NULL;
TaskHandle_t xOutTaskHandle = NULL;

/* Synchronization: count of values sent and received */
static volatile int values_sent = 0;
static volatile int values_received = 0;

/* Task function prototypes */
void vInTask(void *pvParameters);
void vMpyTask(void *pvParameters);
void vOutTask(void *pvParameters);

uintptr_t get_thread_local_value(uint32_t index)
{
    return (uintptr_t)pvTaskGetThreadLocalStoragePointer(NULL, index);
}

int main(void)
{
    obcp_engine_context.obcp_engine_get_thread_local_value = get_thread_local_value;
    initialise_monitor_handles();
    queues_clear();

    xPrintMutex = xSemaphoreCreateMutex();

    xTaskCreate(vInTask,
                "IN",
                256,
                NULL,
                2,
                &xInTaskHandle);

    xTaskCreate(vMpyTask,
                "MPy",
                2048,
                NULL,
                1,
                &xMpyTaskHandle);

    xTaskCreate(vOutTask,
                "OUT",
                256,
                NULL,
                1,
                &xOutTaskHandle);

    vTaskStartScheduler();

    /* Should never reach here */
    while (1)
        ;

    return 0;
}

void vInTask(void *pvParameters)
{
    (void)pvParameters;
    int32_t counter = 1;

    safe_printf("[IN] Task started\n");

    vTaskDelay(pdMS_TO_TICKS(100));

    while (counter <= NUM_VALUES)
    {
        while (!obcp_can_send_packet(CHANNEL_IN))
        {
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        char packet[4];
        packet[0] = counter & 0xFF;
        packet[1] = (counter >> 8) & 0xFF;
        packet[2] = (counter >> 16) & 0xFF;
        packet[3] = (counter >> 24) & 0xFF;

        if (obcp_send_packet(CHANNEL_IN, sizeof(packet), packet))
        {
            safe_printf("[IN] Sent: %d\n", (int)counter);
            values_sent++;
            counter++;
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }

    safe_printf("[IN] Task complete, sent %d values\n", values_sent);

    vTaskSuspend(NULL);
}

void vMpyTask(void *pvParameters)
{
    (void)pvParameters;
    mp_state_ctx_t mp_state_ctx;

    safe_printf("[MPy] Task started\n");

    vTaskDelay(pdMS_TO_TICKS(50));

    vTaskSetThreadLocalStoragePointer(NULL, obcp_thread_local_value_index_mp_state, &mp_state_ctx);

    int stack_top;
    mp_embed_init(&mp_heap[0], sizeof(mp_heap), &stack_top);
    mp_embed_exec_str(mp_script);
    mp_embed_deinit();

    safe_printf("[MPy] Task complete\n");

    vTaskSuspend(NULL);
}

void vOutTask(void *pvParameters)
{
    (void)pvParameters;

    safe_printf("[OUT] Task started\n");

    vTaskDelay(pdMS_TO_TICKS(200));

    int timeout_count = 0;
    const int max_timeout = 100;

    while (values_received < NUM_VALUES && timeout_count < max_timeout)
    {
        if (obcp_is_packet_available(CHANNEL_OUT))
        {
            char packet[4];
            uint32_t length = sizeof(packet);

            if (obcp_receive_packet(CHANNEL_OUT, &length, packet, 0))
            {
                int32_t value = packet[0] |
                                (packet[1] << 8) |
                                (packet[2] << 16) |
                                (packet[3] << 24);

                safe_printf("[OUT] Received: %d\n", (int)value);
                values_received++;
                timeout_count = 0;
            }
        }
        else
        {
            timeout_count++;
            vTaskDelay(pdMS_TO_TICKS(100));
        }
    }

    safe_printf("[OUT] Task complete, received %d values\n", values_received);

    safe_printf("\n=== Test Complete ===\n");
    safe_printf("Values sent: %d\n", values_sent);
    safe_printf("Values received: %d\n", values_received);

    if (values_received == NUM_VALUES)
    {
        safe_printf("SUCCESS: All values processed correctly!\n");
        semihosting_exit(0);
    }
    else
    {
        safe_printf("FAILURE: Not all values were received\n");
        semihosting_exit(-1);
    }

    vTaskSuspend(NULL);
}

/* Required FreeRTOS hook functions */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    safe_printf("Stack overflow in task: %s\n", pcTaskName);
    while (1)
        ;
}

void vApplicationMallocFailedHook(void)
{
    safe_printf("Malloc failed!\n");
    while (1)
        ;
}

void vApplicationIdleHook(void)
{
    /* Idle task - can be used for low-power mode */
}
