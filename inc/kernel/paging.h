#ifndef PAGING_H
#define PAGING_H

#include "kernel/pmm.h"
#include "kernel/stdint.h"

#define PTE_P   0x1
#define PTE_RW  0x2
#define PTE_US  0x4

#define USER_VA_BASE  0x40000000u

void paging_init(uint32_t max_phy);
void vmm_map_page(uint32_t va, uint32_t pa, uint32_t flags);
void make_user_page(void);

#endif