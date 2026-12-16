/**
 * Copyright (c) 2022 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include <string.h>

#include "FreeRTOS.h"
#include "task.h"
#include "can2040.h"
#include <queue.h>
#include "can.h"

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"

int count = 0;
bool on = false;

#define MAIN_TASK_PRIORITY      ( tskIDLE_PRIORITY + 1UL )
#define BLINK_TASK_PRIORITY     ( tskIDLE_PRIORITY + 2UL )
#define CAN_TASK_PRIORITY       ( tskIDLE_PRIORITY + 3UL )

#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE


void blink_task(__unused void *params) {
    hard_assert(cyw43_arch_init() == PICO_OK);
    while (true) {
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, on);
        if (count++ % 11) on = !on;
        vTaskDelay(500);
    }
}

void can_task_tx(__unused void *params) {
    struct can2040_msg msg;   // TX's own copy, the RX task can't overwrite it
    msg.id = MSG_ID;
    msg.dlc = 8; // 8 bytes means 8 characters
    memcpy(msg.data, "HI PICO!", 8);
    for (;;) {
        // low priority message ID
        if (MSG_ID == 0x400) {
            can_send(&msg);
            vTaskDelay((TickType_t) 1000);
        }
        else {
            can_send(&msg);
            busy_wait_us(1000);
        }
    }
}

void can_task_rx(__unused void *params) {
    struct can2040_msg msg;   // RX's own copy for received frames
    for (;;) {
        if (xQueueReceive(receiver, &msg, portMAX_DELAY) == pdPASS) {
            printf("Msg 0x%03lx received: %.*s\n",
                   (unsigned long)msg.id, (int)msg.dlc, (char *)msg.data);
        }
    }
}

void main_task(__unused void *params) {
    // Create the queue and start CAN exactly once, before either task uses them
    receiver = xQueueCreate(20, sizeof(struct can2040_msg));
    canbus_setup();
    xTaskCreate(blink_task, "BlinkThread",
                BLINK_TASK_STACK_SIZE, NULL, BLINK_TASK_PRIORITY, NULL);
    
    // Low priority pico should have high priority task so it immediately executes
    if (MSG_ID == 0x400)
        xTaskCreate(can_task_tx, "CanTXThread",
                    MAIN_TASK_STACK_SIZE, NULL, CAN_TASK_PRIORITY, NULL);
    else
        xTaskCreate(can_task_tx, "CanTXThread",
                    MAIN_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1, NULL);

    xTaskCreate(can_task_rx, "CanRXThread",
                MAIN_TASK_STACK_SIZE, NULL, CAN_TASK_PRIORITY, NULL);
    for (;;) {
        vTaskSuspend(NULL);
    }
}

int main( void )
{
    stdio_init_all();
    const char *rtos_name;
    rtos_name = "FreeRTOS";
    TaskHandle_t task;
    xTaskCreate(main_task, "MainThread",
                MAIN_TASK_STACK_SIZE, NULL, MAIN_TASK_PRIORITY, &task);
    vTaskStartScheduler();
    return 0;
}
