#include <can2040.h>
#include <hardware/regs/intctrl.h>
#include <stdio.h>
#include <pico/stdlib.h>
#include "FreeRTOS.h"
#include <queue.h>
#include <task.h>

extern QueueHandle_t receiver;
extern TaskHandle_t tx_task;

void canbus_setup(void);
int can_send(struct can2040_msg *msg);