#ifndef PMM_H
#define PMM_H

#include "kernel/stdint.h"
#include "kernel/kernel.h"
#include "kernel/mmap.h"
#include "kernel/heap.h"

#define PMM_PAGE_SIZE 4096u
#define PMM_MAX_PAGES (512 * 1024 * 1024 / PMM_PAGE_SIZE)

void pmm_init(void);
uint32_t pmm_alloc_page(void);
void pmm_free_page(uint32_t addr);
uint32_t pmm_free_page_count(void);

#endif