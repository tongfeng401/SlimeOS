#include "kernel/mmap.h"

mmap_entry_t mmap_copy[64];
uint32_t mmap_count;

void parse_mmap(uint32_t info_addr) {
    mmap_count = 0;
    multiboot_info_t *info = (multiboot_info_t *)info_addr;

    if (!(info->flags & 0x40))
    {
        kprint("no mmap\n");
        return;
    }

    uint32_t p = info->mmap_addr;
    uint32_t end = p + info->mmap_length;

    while (p < end && mmap_count < 64)
    {
        mmap_entry_t *e = (mmap_entry_t *)p;
        mmap_copy[mmap_count++] = *e;
        /* 打印 base/length/type 验证 */
        p += e->size + 4;
    }
}

uint32_t calc_max_phy(void)
{
    uint32_t max;

    for (uint32_t i = 0; i < mmap_count; i++)
    {
        mmap_entry_t *e = &mmap_copy[i];
        if (e->type != 1) continue;
        if (e->base >> 32 != 0) continue;
        uint32_t end = (uint32_t)e->base + (uint32_t)e->length;
        if (end > max) max = end;
    }
    
    return max;
}