#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>

void memory_init(uint32_t multiboot_magic, uint32_t multiboot_info_addr);
uint32_t memory_alloc_page(void);

#endif
