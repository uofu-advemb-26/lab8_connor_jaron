#include <can2040.h>
#include <hardware/regs/intctrl.h>
#include <stdio.h>
#include <pico/stdlib.h>
#include "FreeRTOS.h"
#include <queue.h>

extern QueueHandle_t receiver;

void canbus_setup(void);
void can_send(struct can2040_msg *msg);