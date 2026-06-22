#include <stddef.h>
#include <stdint.h>

#include "heap.h"
#include "idt.h"
#include "irq.h"
#include "memory.h"
#include "paging.h"
#include "pic.h"
#include "pit.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY ((volatile uint16_t*)0xB8000)

enum vga_color {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_LIGHT_GREY = 7,
};

static size_t terminal_row;
static size_t terminal_column;
static uint8_t terminal_color;
static volatile uint16_t* terminal_buffer;

static uint8_t vga_entry_color(enum vga_color foreground, enum vga_color background) {
    return foreground | background << 4;
}

static uint16_t vga_entry(unsigned char character, uint8_t color) {
    return (uint16_t)character | (uint16_t)color << 8;
}

static void terminal_putentryat(char character, uint8_t color, size_t x, size_t y) {
    terminal_buffer[y * VGA_WIDTH + x] = vga_entry(character, color);
}

static void terminal_scroll(void) {
    for (size_t y = 1; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            terminal_buffer[(y - 1) * VGA_WIDTH + x] = terminal_buffer[y * VGA_WIDTH + x];
        }
    }

    for (size_t x = 0; x < VGA_WIDTH; x++) {
        terminal_putentryat(' ', terminal_color, x, VGA_HEIGHT - 1);
    }
}

static void terminal_newline(void) {
    terminal_column = 0;

    if (++terminal_row == VGA_HEIGHT) {
        terminal_scroll();
        terminal_row = VGA_HEIGHT - 1;
    }
}

void terminal_init(void) {
    terminal_row = 0;
    terminal_column = 0;
    terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
    terminal_buffer = VGA_MEMORY;

    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            terminal_putentryat(' ', terminal_color, x, y);
        }
    }
}

void terminal_putchar(char character) {
    if (character == '\n') {
        terminal_newline();
        return;
    }

    terminal_putentryat(character, terminal_color, terminal_column, terminal_row);

    if (++terminal_column == VGA_WIDTH) {
        terminal_newline();
    }
}

void terminal_write(const char* str) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        terminal_putchar(str[i]);
    }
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

void kernel_main(uint32_t multiboot_magic, uint32_t multiboot_info_addr) {
    uint32_t last_displayed = 0;

    terminal_init();
    terminal_write("Welcome to the microkernel!\n");
    terminal_write("VGA text output is ready.\n");
    memory_init(multiboot_magic, multiboot_info_addr);

    idt_init();
    paging_init();
    heap_init();
    if (heap_alloc(64) != 0) {
        terminal_write("Kernel heap test allocation ready.\n");
    }

    pic_init();
    pit_init();
    terminal_write("Hardware IRQ handlers ready.\n");
    terminal_write("Timer ticks: ");

    __asm__ volatile ("sti");

    while (1) {
        if (timer_ticks >= last_displayed + 100) {
            last_displayed = timer_ticks;
            terminal_write_uint(timer_ticks);
            terminal_write("\n");
        }

        __asm__ volatile ("hlt");
    }
}
