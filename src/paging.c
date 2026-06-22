#include "paging.h"

#include <stdint.h>

#define PAGE_SIZE 4096
#define PAGE_ENTRIES 1024 
#define IDENTITY_TABLES 16
#define PAGE_PRESENT 0x1
#define PAGE_WRITABLE 0x2
#define CR0_PAGING 0x80000000

static uint32_t page_directory[PAGE_ENTRIES] __attribute__((aligned(PAGE_SIZE)));
static uint32_t identity_page_tables[IDENTITY_TABLES][PAGE_ENTRIES] __attribute__((aligned(PAGE_SIZE)));

extern void terminal_write(const char* str);

static void paging_load_directory(uint32_t* directory) {
    __asm__ volatile ("mov %0, %%cr3" : : "r"(directory) : "memory");
}

static uint32_t align_down(uint32_t value, uint32_t alignment) {
    return value & ~(alignment - 1);
}

static void paging_flush_tlb(void) {
    paging_load_directory(page_directory);
}

static void paging_enable(void) {
    uint32_t cr0;

    __asm__ volatile ("mov %%cr0, %0" : "=r"(cr0));
    cr0 |= CR0_PAGING;
    __asm__ volatile ("mov %0, %%cr0" : : "r"(cr0) : "memory");
}

int paging_identity_map_page(uint32_t physical_addr) {
    uint32_t page_addr = align_down(physical_addr, PAGE_SIZE);
    uint32_t directory_index = page_addr / (PAGE_SIZE * PAGE_ENTRIES);
    uint32_t table_index = (page_addr / PAGE_SIZE) % PAGE_ENTRIES;

    if (directory_index >= IDENTITY_TABLES) {
        return 0;
    }

    if ((page_directory[directory_index] & PAGE_PRESENT) == 0) {
        page_directory[directory_index] = ((uint32_t)identity_page_tables[directory_index]) | PAGE_PRESENT | PAGE_WRITABLE;
    }

    identity_page_tables[directory_index][table_index] = page_addr | PAGE_PRESENT | PAGE_WRITABLE;
    paging_flush_tlb();

    return 1;
}

void paging_init(void) {
    for (uint32_t i = 0; i < PAGE_ENTRIES; i++) {
        page_directory[i] = 0;
    }

    for (uint32_t table = 0; table < IDENTITY_TABLES; table++) {
        for (uint32_t entry = 0; entry < PAGE_ENTRIES; entry++) {
            identity_page_tables[table][entry] = 0;
        }
    }

    for (uint32_t entry = 0; entry < PAGE_ENTRIES; entry++) {
        paging_identity_map_page(entry * PAGE_SIZE);
    }

    paging_load_directory(page_directory);
    paging_enable();

    terminal_write("Paging enabled with 4 MiB identity map.\n");
}
