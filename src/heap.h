#ifndef HEAP_H
#define HEAP_H

#include <stdint.h>

void heap_init(void);
void* heap_alloc(uint32_t size);

#endif
