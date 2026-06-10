#include "idt.h"

#include <stdint.h>
#include <stddef.h>

#define IDT_ENTRIES 256
#define KERNEL_CODE_SEGMENT 0x08
#define IDT_INTERRUPT_GATE 0x8E

struct idt_entry {
    uint16_t base_low;
    uint16_t selector;
    uint8_t zero;
    uint8_t flags;
    uint16_t base_high;
} __attribute__((packed));

struct idt_pointer {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

extern void terminal_putchar(char character);
extern void terminal_write(const char* str);

extern void isr0(void);
extern void isr1(void);
extern void isr2(void);
extern void isr3(void);
extern void isr4(void);
extern void isr5(void);
extern void isr6(void);
extern void isr7(void);
extern void isr8(void);
extern void isr9(void);
extern void isr10(void);
extern void isr11(void);
extern void isr12(void);
extern void isr13(void);
extern void isr14(void);
extern void isr15(void);
extern void isr16(void);
extern void isr17(void);
extern void isr18(void);
extern void isr19(void);
extern void isr20(void);
extern void isr21(void);
extern void isr22(void);
extern void isr23(void);
extern void isr24(void);
extern void isr25(void);
extern void isr26(void);
extern void isr27(void);
extern void isr28(void);
extern void isr29(void);
extern void isr30(void);
extern void isr31(void);

extern void irq32(void);
extern void irq33(void);
extern void irq34(void);
extern void irq35(void);
extern void irq36(void);
extern void irq37(void);
extern void irq38(void);
extern void irq39(void);
extern void irq40(void);
extern void irq41(void);
extern void irq42(void);
extern void irq43(void);
extern void irq44(void);
extern void irq45(void);
extern void irq46(void);
extern void irq47(void);

static struct idt_entry idt[IDT_ENTRIES];
static struct idt_pointer idt_descriptor;

static void (*const exception_stubs[32])(void) = {
    isr0, isr1, isr2, isr3, isr4, isr5, isr6, isr7,
    isr8, isr9, isr10, isr11, isr12, isr13, isr14, isr15,
    isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23,
    isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31,
};

static void (*const irq_stubs[16])(void) = {
    irq32, irq33, irq34, irq35, irq36, irq37, irq38, irq39,
    irq40, irq41, irq42, irq43, irq44, irq45, irq46, irq47,
};

static const char* const exception_names[32] = {
    "Division by zero",
    "Debug",
    "Non-maskable interrupt",
    "Breakpoint",
    "Overflow",
    "Bound range exceeded",
    "Invalid opcode",
    "Device not available",
    "Double fault",
    "Coprocessor segment overrun",
    "Invalid TSS",
    "Segment not present",
    "Stack-segment fault",
    "General protection fault",
    "Page fault",
    "Reserved",
    "x87 floating-point exception",
    "Alignment check",
    "Machine check",
    "SIMD floating-point exception",
    "Virtualization exception",
    "Control protection exception",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Hypervisor injection exception",
    "VMM communication exception",
    "Security exception",
    "Reserved",
};

static void idt_set_gate(uint8_t vector, void (*handler)(void), uint16_t selector, uint8_t flags) {
    uint32_t base = (uint32_t)handler;

    idt[vector].base_low = (uint16_t)(base & 0xFFFF);
    idt[vector].selector = selector;
    idt[vector].zero = 0;
    idt[vector].flags = flags;
    idt[vector].base_high = (uint16_t)((base >> 16) & 0xFFFF);
}

static void terminal_write_uint(uint32_t value) {
    char buffer[10];
    size_t length = 0;

    if (value == 0) {
        terminal_putchar('0');
        return;
    }

    while (value > 0) {
        buffer[length++] = (char)('0' + value % 10);
        value /= 10;
    }

    while (length > 0) {
        terminal_putchar(buffer[--length]);
    }
}

void idt_init(void) {
    idt_descriptor.limit = (uint16_t)(sizeof(idt) - 1);
    idt_descriptor.base = (uint32_t)&idt;

    for (uint8_t vector = 0; vector < 32; vector++) {
        idt_set_gate(vector, exception_stubs[vector], KERNEL_CODE_SEGMENT, IDT_INTERRUPT_GATE);
    }

    for (uint8_t irq = 0; irq < 16; irq++) {
        idt_set_gate((uint8_t)(32 + irq), irq_stubs[irq], KERNEL_CODE_SEGMENT, IDT_INTERRUPT_GATE);
    }

    __asm__ volatile ("lidt %0" : : "m"(idt_descriptor));
}

void isr_handler(uint32_t vector, uint32_t error_code) {
    __asm__ volatile ("cli");

    terminal_write("\nCPU exception ");
    terminal_write_uint(vector);
    terminal_write(": ");

    if (vector < 32) {
        terminal_write(exception_names[vector]);
    } else {
        terminal_write("Unknown");
    }

    terminal_write("\nError code: ");
    terminal_write_uint(error_code);
    terminal_write("\nKernel halted.");

    while (1) {
        __asm__ volatile ("hlt");
    }
}
