#ifndef MMAP_H
#define MMAP_H

#include "kernel/stdint.h"
#include "kernel/multiboot.h"
#include "kernel/kernel.h"

extern mmap_entry_t mmap_copy[64];
extern uint32_t     mmap_count;

void parse_mmap(uint32_t info_addr);
uint32_t calc_max_phy(void);

#endif