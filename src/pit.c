#include "pit.h"

#include "port.h"

#define PIT_CHANNEL0_DATA 0x40
#define PIT_COMMAND 0x43
#define PIT_FREQUENCY 1193182
#define PIT_TARGET_HZ 100

void pit_init(void) {
    uint32_t divisor = PIT_FREQUENCY / PIT_TARGET_HZ;

    outb(PIT_COMMAND, 0x36);
    outb(PIT_CHANNEL0_DATA, (uint8_t)(divisor & 0xFF));
    outb(PIT_CHANNEL0_DATA, (uint8_t)((divisor >> 8) & 0xFF));
}
