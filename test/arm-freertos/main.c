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
#include "../mocks/datapool.h"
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

/* FreeRTOS queues for packet exchange */
static QueueHandle_t xChannelQueues[2] = {NULL, NULL};
#define QUEUE_LENGTH 5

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
    "        value = data[0]\n"
    "        result = value * 2\n"
    "        out = bytes([result])\n"
    "        obcppackets.sendpacket(1, out)\n"
    "        count += 1\n"
    "";

    static const char *mp_in_script =
        "import obcppackets\n"
        "import obcpdatapool\n"
        "import obcptime\n"
        "count = 0\n"
        "i = 1\n"
        "while i <= %d:\n"
        "    data = bytes([i])\n"
        "    try:\n"
        "        obcppackets.sendpacket(0, data)\n"
        "        count += 1\n"
        "    except:\n"
        "        pass\n"
        "    i = i + 1\n"
        "    obcpdatapool.writeintparameter(100, count)\n"
        "    obcptime.wait(100)\n";

    static const char *mp_out_script =
        "import obcppackets\n"
        "import obcpdatapool\n"
        "import obcpio\n"
        "count = 0\n"
        "while count < %d:\n"
        "    data = obcppackets.receivepacket(1, 100)\n"
        "    if data:\n"
        "        value = data[0]\n"
        "        obcpio.write('OBCP received: ' + str(value))\n"
        "        count += 1\n"
        "    obcpdatapool.writeintparameter(101, count)\n";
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

/* Thread local accessor */
uintptr_t get_thread_local_value(uint32_t index)
{
    return (uintptr_t)pvTaskGetThreadLocalStoragePointer(NULL, index);
}

/* FreeRTOS specific mocks */
bool obcp_wait(const uint32_t milliseconds)
{
    vTaskDelay(pdMS_TO_TICKS(milliseconds));
    return true;
}

bool obcp_send_packet(const uint32_t channel, const uint32_t length, const char *const data)
{
    if (channel > CHANNEL_OUT || xChannelQueues[channel] == NULL)
    {
        return false;
    }
    if (length > MAX_PACKET_SIZE)
    {
        return false;
    }

    packet_t pkt;
    pkt.length = length;
    memcpy(pkt.data, data, length);

    safe_printf("[QUEUE] Sending %lu bytes to channel %lu\n", (unsigned long)length, (unsigned long)channel);

    if (xQueueSend(xChannelQueues[channel], &pkt, pdMS_TO_TICKS(100)) != pdTRUE)
    {
        safe_printf("[QUEUE] Failed to send - queue full\n");
        return false;
    }
    return true;
}

bool obcp_receive_packet(const uint32_t channel, uint32_t *length, char *data, uint32_t timeout_milliseconds)
{
    if (channel > CHANNEL_OUT || xChannelQueues[channel] == NULL)
    {
        return false;
    }

    packet_t pkt;
    TickType_t ticks = (timeout_milliseconds == 0) ? 0 : pdMS_TO_TICKS(timeout_milliseconds);

    if (xQueueReceive(xChannelQueues[channel], &pkt, ticks) != pdTRUE)
    {
        return false;
    }

    if (pkt.length > *length)
    {
        return false;
    }

    *length = pkt.length;
    memcpy(data, pkt.data, pkt.length);
    safe_printf("[QUEUE] Received %lu bytes from channel %lu\n", (unsigned long)pkt.length, (unsigned long)channel);
    return true;
}

bool obcp_is_packet_available(const uint32_t channel)
{
    if (channel > CHANNEL_OUT || xChannelQueues[channel] == NULL)
    {
        return false;
    }
    return uxQueueMessagesWaiting(xChannelQueues[channel]) > 0;
}

bool obcp_write(const char *text, size_t length)
{
    safe_printf(text);
}

int main(void)
{
    xChannelQueues[CHANNEL_IN] = xQueueCreate(QUEUE_LENGTH, sizeof(packet_t));
    xChannelQueues[CHANNEL_OUT] = xQueueCreate(QUEUE_LENGTH, sizeof(packet_t));

    // Use standard mocks for datapool - thread (un)safety should not be an issue
    datapool_init_context();
    // Register FreeRTOS specific mocks, which are thread safe and time aware
    obcp_engine_context.obcp_wait = obcp_wait;
    obcp_engine_context.obcp_send_packet = obcp_send_packet;
    obcp_engine_context.obcp_receive_packet = obcp_receive_packet;
    obcp_engine_context.obcp_is_packet_available = obcp_is_packet_available;
    obcp_engine_context.obcp_engine_get_thread_local_value = get_thread_local_value;
    obcp_engine_context.obcp_write = obcp_write;

    initialise_monitor_handles();
    queues_clear();

    xPrintMutex = xSemaphoreCreateMutex();

    xTaskCreate(vInTask,
                "IN",
                4096,
                NULL,
                2,
                &xInTaskHandle);

    xTaskCreate(vMpyTask,
                "MPy",
                8192,
                NULL,
                1,
                &xMpyTaskHandle);

    xTaskCreate(vOutTask,
                "OUT",
                4096,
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
    mp_state_ctx_t mp_state_ctx;
    char mp_heap[2 * 1024];

    safe_printf("[IN] Task started\n");

    vTaskDelay(pdMS_TO_TICKS(100));

    /* Set thread-local MicroPython state for this task */
    vTaskSetThreadLocalStoragePointer(NULL, obcp_thread_local_value_index_mp_state, &mp_state_ctx);

    char script_buf[512];
    snprintf(script_buf, sizeof(script_buf), mp_in_script, NUM_VALUES);

    int stack_top;
    mp_embed_init(&mp_heap[0], sizeof(mp_heap), &stack_top);
    mp_embed_exec_str(script_buf);
    mp_embed_deinit();

    /* Read how many values the script says it sent */
    int32_t sent_count = 0;
    if (mock_obcp_read_int_parameter(100, &sent_count))
    {
        values_sent = sent_count;
    }

    safe_printf("[IN] Task complete, sent %d values\n", values_sent);

    vTaskSuspend(NULL);
}

void vMpyTask(void *pvParameters)
{
    (void)pvParameters;
    mp_state_ctx_t mp_state_ctx;
    char mp_heap[4 * 1024];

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
    mp_state_ctx_t mp_state_ctx;
    char mp_heap[3 * 1024];

    safe_printf("[OUT] Task started\n");

    vTaskDelay(pdMS_TO_TICKS(200));

    /* Set thread-local MicroPython state for this task */
    vTaskSetThreadLocalStoragePointer(NULL, obcp_thread_local_value_index_mp_state, &mp_state_ctx);

    char script_buf[512];
    snprintf(script_buf, sizeof(script_buf), mp_out_script, NUM_VALUES);

    int stack_top;
    mp_embed_init(&mp_heap[0], sizeof(mp_heap), &stack_top);
    mp_embed_exec_str(script_buf);
    mp_embed_deinit();

    /* Read how many values the script says it received */
    int32_t recv_count = 0;
    if (mock_obcp_read_int_parameter(101, &recv_count))
    {
        values_received = recv_count;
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
    printf("Stack overflow in task: %s\n", pcTaskName);
    while (1)
        ;
}

void vApplicationMallocFailedHook(void)
{
    printf("Malloc failed!\n");
    while (1)
        ;
}

void vApplicationIdleHook(void)
{
    /* Idle task - can be used for low-power mode */
}
