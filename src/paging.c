#include "paging.h"

#include <stdint.h>

#define PAGE_SIZE 4096
#define PAGE_ENTRIES 1024
#define PAGE_PRESENT 0x1
#define PAGE_WRITABLE 0x2
#define CR0_PAGING 0x80000000

static uint32_t page_directory[PAGE_ENTRIES] __attribute__((aligned(PAGE_SIZE)));
static uint32_t first_page_table[PAGE_ENTRIES] __attribute__((aligned(PAGE_SIZE)));

extern void terminal_write(const char* str);

static void paging_load_directory(uint32_t* directory) {
    __asm__ volatile ("mov %0, %%cr3" : : "r"(directory) : "memory");
}

static void paging_enable(void) {
    uint32_t cr0;

    __asm__ volatile ("mov %%cr0, %0" : "=r"(cr0));
    cr0 |= CR0_PAGING;
    __asm__ volatile ("mov %0, %%cr0" : : "r"(cr0) : "memory");
}

void paging_init(void) {
    for (uint32_t i = 0; i < PAGE_ENTRIES; i++) {
        page_directory[i] = 0;
        first_page_table[i] = (i * PAGE_SIZE) | PAGE_PRESENT | PAGE_WRITABLE;
    }

    page_directory[0] = ((uint32_t)first_page_table) | PAGE_PRESENT | PAGE_WRITABLE;

    paging_load_directory(page_directory);
    paging_enable();

    terminal_write("Paging enabled with 4 MiB identity map.\n");
}
