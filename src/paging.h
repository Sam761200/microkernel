#ifndef PAGING_H
#define PAGING_H

#include <stdint.h>

void paging_init(void);
int paging_identity_map_page(uint32_t physical_addr);

#endif
