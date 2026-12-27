#include "kernel/pmm.h"

extern uint8_t __kernel_start[];
extern uint8_t __kernel_end[];

static uint32_t bitmap[PMM_MAX_PAGES / 32];
static uint32_t free_pages;

static inline void mark_used(uint32_t page)
{
    bitmap[page / 32] |= (1u << (page % 32));
}

static inline void mark_free(uint32_t page)
{
    bitmap[page / 32] &= ~(1u << (page % 32));
}

static inline uint8_t is_used(uint32_t page)
{
    return (bitmap[page / 32] >> (page % 32)) & 1u;
}

static void mark_range_used(uint32_t base, uint32_t lenth)
{
    if (base > PMM_MAX_PAGES * PMM_PAGE_SIZE) return;
    uint32_t first = base / PMM_PAGE_SIZE;
    uint32_t end = (base + lenth + PMM_PAGE_SIZE - 1) / PMM_PAGE_SIZE;
    if (end > PMM_MAX_PAGES) end = PMM_MAX_PAGES;
    
    for (uint32_t p = first; p < end; p++)
    {
        if (!is_used(p))
        {
            mark_used(p);
            free_pages--;
        }
    }
}

static void mark_range_free(uint32_t base, uint32_t lenth)
{
    if (base > PMM_MAX_PAGES * PMM_PAGE_SIZE) return;
    uint32_t first = base / PMM_PAGE_SIZE;
    uint32_t end = (base + lenth + PMM_PAGE_SIZE - 1) / PMM_PAGE_SIZE;
    if (end > PMM_MAX_PAGES) end = PMM_MAX_PAGES;

    for (uint32_t p = first; p < end; p++)
    {
        if (is_used(p))
        {
            mark_free(p);
            free_pages++;
        }
    }
}

void pmm_init(void)
{
    for (uint32_t p = 0; p < PMM_MAX_PAGES / 32; p++) bitmap[p] = 0xffffffffu;
    free_pages = 0;

    for (uint32_t i = 0; i < mmap_count; i++)
    {
        mmap_entry_t *e = &mmap_copy[i];
        if (e->type != 1) continue;
        if (e->base >> 32 != 0) continue;
        uint32_t base = (uint32_t)e->base;
        uint32_t len = (e->length > 0xFFFFFFFFull) ? 0xFFFFFFFFull : (uint32_t)e->length;
        mark_range_free(base, len);
    }
    
    mark_range_used(0, 0x100000);

    uint32_t kstart = (uint32_t)__kernel_start;
    uint32_t kend = ((uint32_t)__kernel_end + 4095) & ~4095u;
    mark_range_used(kstart, kend - kstart);

    if (multiboot_info_addr) mark_range_used(multiboot_info_addr & ~4096u, 4096);

    uint32_t hb = ((uint32_t)__kernel_end + 4095u) & ~4095u;
    mark_range_free(hb, HEAP_SIZE);
    heap_base = hb;
}

uint32_t pmm_alloc_page(void)
{
    for (uint32_t i = 0; i < PMM_MAX_PAGES / 32; i++)
    {
        uint32_t word = bitmap[i];
        if (word == 0xffffffffu) continue;

        for (uint32_t b = 0; b < 32; b++)
        {
            if (!(word & (1u << b)))
            {
                uint32_t page = i * 32 + b;
                mark_used(page);
                free_pages--;
                return page * PMM_PAGE_SIZE;
            }
        }
    }
    return 0;
}

void pmm_free_page(uint32_t addr)
{
    uint32_t page = addr / PMM_PAGE_SIZE;
    if (page > PMM_MAX_PAGES) return;
    if (is_used(page))
    {
        mark_free(page);
        free_pages++;
    }
    
}

uint32_t pmm_free_page_count(void) {return free_pages;}
