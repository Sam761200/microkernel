#ifndef IRQ_H
#define IRQ_H

#include <stdint.h>

extern volatile uint32_t timer_ticks;

void irq_handler(uint32_t vector, uint32_t unused);

#endif
