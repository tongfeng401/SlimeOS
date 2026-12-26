#ifndef PAGING_H
#define PAGING_H

#include "kernel/pmm.h"
#include "kernel/stdint.h"

#define PTE_P   0x1
#define PTE_RW  0x2
#define PTE_US  0x4

void paging_init(uint32_t max_phy);

#endif