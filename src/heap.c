#include "heap.h"

#include "memory.h"
#include "paging.h"

#include <stdint.h>

#define HEAP_ALIGNMENT 8
#define PAGE_SIZE 4096

extern void terminal_write(const char* str);

static uint32_t heap_start;
static uint32_t heap_current;
static uint32_t heap_end;

static uint32_t align_up(uint32_t value, uint32_t alignment) {
    return (value + alignment - 1) & ~(alignment - 1);
}

static int heap_add_page(void) {
    uint32_t page = memory_alloc_page();

    if (page == 0) {
        return 0;
    }

    if (!paging_identity_map_page(page)) {
        return 0;
    }

    if (heap_start == 0) {
        heap_start = page;
        heap_current = page;
        heap_end = page + PAGE_SIZE;
        return 1;
    }

    if (page != heap_end) {
        return 0;
    }

    heap_end += PAGE_SIZE;
    return 1;
}

void heap_init(void) {
    heap_start = 0;
    heap_current = 0;
    heap_end = 0;

    if (!heap_add_page()) {
        terminal_write("Kernel heap unavailable.\n");
        return;
    }

    terminal_write("Kernel heap ready.\n");
}

void* heap_alloc(uint32_t size) {
    if (size == 0 || heap_start == 0) {
        return 0;
    }

    uint32_t allocation_start = align_up(heap_current, HEAP_ALIGNMENT);
    uint32_t allocation_end = allocation_start + size;

    while (allocation_end > heap_end) {
        if (!heap_add_page()) {
            return 0;
        }
    }

    heap_current = allocation_end;
    return (void*)allocation_start;
}
