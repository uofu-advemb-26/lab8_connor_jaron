#include <can.h>

// Both are extern definitions
QueueHandle_t receiver = NULL;  
TaskHandle_t tx_task = NULL;

static struct can2040 cbus;
static void can2040_cb(struct can2040 *cd, uint32_t notify, struct can2040_msg *msg);
static void PIOx_IRQHandler(void);

static void can2040_cb(struct can2040 *cd, uint32_t notify, struct can2040_msg *msg)
{
    BaseType_t woken = pdFALSE;

    // Ignore TX and ERR notifications, and skip if no queue was created
    if (notify == CAN2040_NOTIFY_RX && receiver != NULL) {
        xQueueSendFromISR(receiver, msg, &woken);
    }
    if (notify == CAN2040_NOTIFY_TX && tx_task != NULL) {
        vTaskNotifyGiveFromISR(tx_task, &woken);
    }

    //switch back to rx or tx task if it unblocked them
    portYIELD_FROM_ISR(woken);
}

static void PIOx_IRQHandler(void)
{
    can2040_pio_irq_handler(&cbus);
}

// Returns 0 if the frame was queued, -1 if can2040's 4-slot TX queue is full
int can_send(struct can2040_msg *msg) {
    return can2040_transmit(&cbus, msg);   // can2040_transmit already checks for space
}

void canbus_setup(void)
{
    uint32_t pio_num = 0;
    uint32_t sys_clock = 125000000, bitrate = 500000;
    uint32_t gpio_rx = 4, gpio_tx = 5;

    // Setup canbus
    can2040_setup(&cbus, pio_num);
    can2040_callback_config(&cbus, can2040_cb);

    // Enable irqs
    irq_set_exclusive_handler(PIO0_IRQ_0, PIOx_IRQHandler);
    irq_set_priority(PIO0_IRQ_0, PICO_DEFAULT_IRQ_PRIORITY - 1);
    irq_set_enabled(PIO0_IRQ_0, 1);

    // Start canbus
    can2040_start(&cbus, sys_clock, bitrate, gpio_rx, gpio_tx);
}
