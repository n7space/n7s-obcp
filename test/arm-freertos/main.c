#include <stdio.h>
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"

/* Semihosting support */
extern void initialise_monitor_handles(void);

/* Thread Local Storage index for our counter */
#define TLS_COUNTER_INDEX 0

/* Task handles for Ping and Pong tasks */
TaskHandle_t xPingTaskHandle = NULL;
TaskHandle_t xPongTaskHandle = NULL;

/* Task function prototypes */
void vPingTask(void *pvParameters);
void vPongTask(void *pvParameters);
void vMonitorTask(void *pvParameters);

int main(void)
{
    /* Initialize semihosting for printf support */
    initialise_monitor_handles();
    
    printf("Starting FreeRTOS Ping-Pong Demo\n");
    
    /* Create the Ping task */
    xTaskCreate(vPingTask,           /* Task function */
                "Ping",               /* Task name */
                128,                  /* Stack size (words) */
                NULL,                 /* Task parameters */
                1,                    /* Priority */
                &xPingTaskHandle);    /* Task handle */
    
    /* Create the Pong task */
    xTaskCreate(vPongTask,           /* Task function */
                "Pong",               /* Task name */
                128,                  /* Stack size (words) */
                NULL,                 /* Task parameters */
                1,                    /* Priority */
                &xPongTaskHandle);    /* Task handle */
    
    /* Create the Monitor task */
    xTaskCreate(vMonitorTask,        /* Task function */
                "Monitor",            /* Task name */
                256,                  /* Stack size (words) */
                NULL,                 /* Task parameters */
                2,                    /* Higher priority */
                NULL);                /* Task handle */
    
    /* Start the scheduler */
    vTaskStartScheduler();
    
    /* Should never reach here */
    while(1);
    
    return 0;
}

/* Ping task implementation */
void vPingTask(void *pvParameters)
{
    (void)pvParameters;
    
    /* Initialize counter and store value directly in task local storage */
    int counter = 0;
    vTaskSetThreadLocalStoragePointer(NULL, TLS_COUNTER_INDEX, (void *)(intptr_t)counter);
    
    printf("Ping task started with TLS counter\n");
    
    while(1)
    {
        counter++;
        vTaskSetThreadLocalStoragePointer(NULL, TLS_COUNTER_INDEX, (void *)(intptr_t)counter);
        printf("Ping (count: %d)\n", counter);
        vTaskDelay(pdMS_TO_TICKS(1000)); /* Delay for 1 second */
    }
}

/* Pong task implementation */
void vPongTask(void *pvParameters)
{
    (void)pvParameters;
    
    /* Initialize counter and store value directly in task local storage */
    int counter = 0;
    vTaskSetThreadLocalStoragePointer(NULL, TLS_COUNTER_INDEX, (void *)(intptr_t)counter);
    
    printf("Pong task started with TLS counter\n");
    
    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(500)); /* Delay for 0.5 seconds */
        counter++;
        vTaskSetThreadLocalStoragePointer(NULL, TLS_COUNTER_INDEX, (void *)(intptr_t)counter);
        printf("Pong (count: %d)\n", counter);
        vTaskDelay(pdMS_TO_TICKS(500)); /* Delay for 0.5 seconds */
    }
}

/* Monitor task implementation */
void vMonitorTask(void *pvParameters)
{
    (void)pvParameters;
    
    printf("Monitor task started\n");
    
    /* Wait a bit for other tasks to initialize */
    vTaskDelay(pdMS_TO_TICKS(500));
    
    while(1)
    {
        /* Check if task handles are valid */
        if (xPingTaskHandle != NULL && xPongTaskHandle != NULL)
        {
            /* Retrieve counter values directly from task local storage */
            int pingCounter = (int)(intptr_t)pvTaskGetThreadLocalStoragePointer(xPingTaskHandle, TLS_COUNTER_INDEX);
            int pongCounter = (int)(intptr_t)pvTaskGetThreadLocalStoragePointer(xPongTaskHandle, TLS_COUNTER_INDEX);
            
            printf("[MONITOR] Ping counter: %d, Pong counter: %d\n", pingCounter, pongCounter);
        }
        
        /* Check every 3 seconds */
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

/* Required FreeRTOS hook functions */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    printf("Stack overflow in task: %s\n", pcTaskName);
    while(1);
}

void vApplicationMallocFailedHook(void)
{
    printf("Malloc failed!\n");
    while(1);
}

void vApplicationIdleHook(void)
{
    /* Idle task - can be used for low-power mode */
}
