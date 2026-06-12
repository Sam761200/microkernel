#include "memory.h"

#include <stddef.h>
#include <stdint.h>

#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002
#define MULTIBOOT_FLAG_MEMORY 0x00000001
#define MULTIBOOT_FLAG_MMAP 0x00000040
#define MULTIBOOT_MEMORY_AVAILABLE 1
#define PAGE_SIZE 4096
#define MIN_ALLOC_ADDR 0x00100000

struct multiboot_info {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    uint32_t syms[4];
    uint32_t mmap_length;
    uint32_t mmap_addr;
} __attribute__((packed));

struct multiboot_mmap_entry {
    uint32_t size;
    uint32_t base_addr_low;
    uint32_t base_addr_high;
    uint32_t length_low;
    uint32_t length_high;
    uint32_t type;
} __attribute__((packed));

extern uint8_t __kernel_start;
extern uint8_t __kernel_end;

extern void terminal_putchar(char character);
extern void terminal_write(const char* str);

static uint32_t next_free_page;
static uint32_t allocation_limit;
static uint32_t allocated_pages;

static uint32_t align_up(uint32_t value, uint32_t alignment) {
    return (value + alignment - 1) & ~(alignment - 1);
}

static uint32_t align_down(uint32_t value, uint32_t alignment) {
    return value & ~(alignment - 1);
}

static uint32_t max_u32(uint32_t left, uint32_t right) {
    return left > right ? left : right;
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

static void terminal_write_hex(uint32_t value) {
    static const char digits[] = "0123456789ABCDEF";

    terminal_write("0x");

    for (int shift = 28; shift >= 0; shift -= 4) {
        terminal_putchar(digits[(value >> shift) & 0xF]);
    }
}

static void memory_print_kernel_range(void) {
    uint32_t kernel_start = (uint32_t)&__kernel_start;
    uint32_t kernel_end = (uint32_t)&__kernel_end;
    uint32_t kernel_size_kib = (kernel_end - kernel_start + 1023) / 1024;

    terminal_write("Kernel range: ");
    terminal_write_hex(kernel_start);
    terminal_write(" - ");
    terminal_write_hex(kernel_end);
    terminal_write(" (");
    terminal_write_uint(kernel_size_kib);
    terminal_write(" KiB)\n");
}

static void memory_print_mmap(const struct multiboot_info* multiboot_info) {
    uint32_t mmap_end = multiboot_info->mmap_addr + multiboot_info->mmap_length;
    uint32_t available_kib = 0;
    uint32_t region_count = 0;

    for (uint32_t addr = multiboot_info->mmap_addr; addr < mmap_end;) {
        const struct multiboot_mmap_entry* entry = (const struct multiboot_mmap_entry*)addr;

        if (entry->type == MULTIBOOT_MEMORY_AVAILABLE) {
            available_kib += entry->length_low / 1024;
        }

        region_count++;
        addr += entry->size + sizeof(entry->size);
    }

    terminal_write("Memory map regions: ");
    terminal_write_uint(region_count);
    terminal_write("\nAvailable memory: ");
    terminal_write_uint(available_kib / 1024);
    terminal_write(" MiB\n");
}

static void memory_setup_allocator(const struct multiboot_info* multiboot_info) {
    uint32_t mmap_end = multiboot_info->mmap_addr + multiboot_info->mmap_length;
    uint32_t kernel_end = align_up((uint32_t)&__kernel_end, PAGE_SIZE);

    next_free_page = 0;
    allocation_limit = 0;
    allocated_pages = 0;

    for (uint32_t addr = multiboot_info->mmap_addr; addr < mmap_end;) {
        const struct multiboot_mmap_entry* entry = (const struct multiboot_mmap_entry*)addr;

        if (entry->type == MULTIBOOT_MEMORY_AVAILABLE && entry->base_addr_high == 0 && entry->length_high == 0) {
            uint32_t region_start = align_up(max_u32(entry->base_addr_low, max_u32(kernel_end, MIN_ALLOC_ADDR)), PAGE_SIZE);
            uint32_t region_end = align_down(entry->base_addr_low + entry->length_low, PAGE_SIZE);

            if (region_start < region_end) {
                next_free_page = region_start;
                allocation_limit = region_end;
                break;
            }
        }

        addr += entry->size + sizeof(entry->size);
    }

    if (next_free_page == 0) {
        terminal_write("Physical page allocator unavailable.\n");
        return;
    }

    terminal_write("Page allocator range: ");
    terminal_write_hex(next_free_page);
    terminal_write(" - ");
    terminal_write_hex(allocation_limit);
    terminal_write("\nFree pages: ");
    terminal_write_uint((allocation_limit - next_free_page) / PAGE_SIZE);
    terminal_write("\n");
}

uint32_t memory_alloc_page(void) {
    if (next_free_page == 0 || next_free_page + PAGE_SIZE > allocation_limit) {
        return 0;
    }

    uint32_t page = next_free_page;
    next_free_page += PAGE_SIZE;
    allocated_pages++;

    return page;
}

void memory_init(uint32_t multiboot_magic, uint32_t multiboot_info_addr) {
    terminal_write("Memory initialization...\n");
    memory_print_kernel_range();

    if (multiboot_magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        terminal_write("Invalid Multiboot magic: ");
        terminal_write_hex(multiboot_magic);
        terminal_write("\n");
        return;
    }

    const struct multiboot_info* multiboot_info = (const struct multiboot_info*)multiboot_info_addr;

    if ((multiboot_info->flags & MULTIBOOT_FLAG_MEMORY) != 0) {
        terminal_write("Lower memory: ");
        terminal_write_uint(multiboot_info->mem_lower);
        terminal_write(" KiB\nUpper memory: ");
        terminal_write_uint(multiboot_info->mem_upper / 1024);
        terminal_write(" MiB\n");
    } else {
        terminal_write("Basic memory information unavailable.\n");
    }

    if ((multiboot_info->flags & MULTIBOOT_FLAG_MMAP) != 0) {
        memory_print_mmap(multiboot_info);
        memory_setup_allocator(multiboot_info);

        uint32_t test_page = memory_alloc_page();
        terminal_write("Allocated test page: ");
        terminal_write_hex(test_page);
        terminal_write("\nAllocated pages: ");
        terminal_write_uint(allocated_pages);
        terminal_write("\n");
    } else {
        terminal_write("Multiboot memory map unavailable.\n");
    }
}
