#include "irq.h"

#include "pic.h"

volatile uint32_t timer_ticks;

void irq_handler(uint32_t vector, uint32_t unused) {
    (void)unused;

    uint32_t irq = vector - IRQ_BASE;

    if (irq == 0) {
        timer_ticks++;
    }

    pic_send_eoi((uint8_t)irq);
}
