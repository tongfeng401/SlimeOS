#include<pmm.h>

static uint8_t memory_map[BITMAP_MAX_SIZE];
uint32_t page_pd_addr = 0;

uint32_t page_count = 0;

void pmm_set_page(uint32_t page)
{
    if (page >= page_count) return;
    memory_map[page / 8] |= 1 << (page % 8);
}
void pmm_clear_page(uint32_t page)
{
    if (page >= page_count) return;
    memory_map[page / 8] &= ~(1 << (page % 8));
}

uint8_t pmm_test_page(uint32_t page)
{
    if (page >= page_count) return 1;
    return memory_map[page / 8] & 1 << (page % 8);
}

uint32_t pmm_alloc_page()
{
    for (size_t i = 0; i < page_count; i++)
    {
        if (!pmm_test_page(i))
        {
            pmm_set_page(i);
            return i * PAGE_SIZE;
        }
        
    }
    return (uint32_t)-1;
    
}
void pmm_free_page(uint32_t addr)
{
    const uint32_t page = addr / PAGE_SIZE;
    pmm_clear_page(page);
}

uint32_t page_init()
{
    // uint32_t kernel_stop_page = ((uint32_t)&_kernel_end + PAGE_SIZE - 1) / PAGE_SIZE;
    uint32_t totle_page = page_count;
    if (totle_page == 0) return 0;
    uint32_t table_count = (totle_page + 1023) / 1024;

    uint32_t page_direction_addr = pmm_alloc_page();

    if (page_direction_addr == (uint32_t)-1)
    {
        return 0;
    }
    

    page_entry_t *page_direction = (page_entry_t*)page_direction_addr;
    for (size_t i = 0; i < PAGE_SIZE / 4; i++)
        {
            ((uint32_t*)page_direction)[i] = 0;
        }

    for (size_t tabble_i = 0; tabble_i < table_count; tabble_i++)
    {
        uint32_t page_table_addr = pmm_alloc_page();
        page_entry_t *kernel_page_table = (page_entry_t*)page_table_addr;
        if (page_table_addr == (uint32_t)-1)
        {
            return 0;
        }
        for (size_t i = 0; i < PAGE_SIZE / 4; i++)
        {
            ((uint32_t*)kernel_page_table)[i] = 0;
        }

        page_direction[tabble_i].present = 1;
        page_direction[tabble_i].rw = 1;
        page_direction[tabble_i].us = 0;
        page_direction[tabble_i].frame = page_table_addr >> 12;
        
        uint32_t base_page = tabble_i * 1024;
        
        for (size_t i = 0; i < PAGE_SIZE / 4 ; i++)
        {
            kernel_page_table[i].present = 1;
            kernel_page_table[i].rw = 1;
            kernel_page_table[i].us = 0;
            kernel_page_table[i].frame = base_page + i;
        }

    }
    
    page_pd_addr = page_direction_addr;
    return page_direction_addr;
}

void pmm_enable(uint32_t page_dir_phys)
{
    __asm__ volatile(
        "mov %0, %%cr3\n"
        "mov %%cr0, %%eax\n"
        "or $0x80000000, %%eax\n"
        "mov %%eax, %%cr0\n"
        ::"r"(page_dir_phys) : "eax", "memory"
    );
}

extern char _kernel_start[], _kernel_end[];

void pmm_init(uint32_t memory_kb)
{
    uint64_t memory = (memory_kb + 3) * 1024;

    if (memory <= MEMORY_MAX_SIZE)
    {
        page_count = memory / PAGE_SIZE;
    }
    else
    {
        page_count = PAGE_MAX_COUNT;
    }

    uint32_t kernel_start_page = (uint32_t)&_kernel_start / PAGE_SIZE;
    uint32_t kernel_stop_page = ((uint32_t)&_kernel_end + PAGE_SIZE - 1) / PAGE_SIZE;

    for (size_t i = 0; i < page_count / 8; i++)
    {
        memory_map[i] = 0;
    }
    
    for (size_t i = kernel_start_page; i < kernel_stop_page; i++)
    {
        pmm_set_page(i);
    }
    
    for (size_t i = 0; i < 256; i++)
    {
        pmm_set_page(i);
    }
    
}

void map_page(uint32_t vir_addr, uint32_t phy_addr, uint32_t flag)
{
    uint32_t pt_index = vir_addr >> 12;
    uint32_t pd_index = (vir_addr >> 22) & 0x3FF;
    
    page_entry_t *pd = (page_entry_t*)page_pd_addr;
    page_entry_t *pt;

    uint32_t pt_phy;

    if (!(pd[pd_index].present))
    {
        pt_phy = pmm_alloc_page();
        if (pt_phy == (uint32_t)-1) return;
        pt = (page_entry_t*)pt_phy;

        pd[pd_index].present = 1;
        pd[pd_index].rw = (flag & 2) ? 1 : 0;
        pd[pd_index].us = (flag & 4) ? 1 : 0;
        pd[pd_index].frame = pt_phy >> 12;
            
        for (size_t i = 0; i < PAGE_SIZE / 4; i++) ((uint32_t*)pt)[i] = 0;
            
    }
    else
    {
        pt_phy = pd[pd_index].frame << 12;
        pt = (page_entry_t*)pt_phy;
    }

    pt[pt_index].present = 1;
    pt[pt_index].rw = (flag & 2) ? 1 : 0;
    pt[pt_index].us = (flag & 4) ? 1 : 0;
    pt[pt_index].frame = phy_addr >> 12;

    __asm__ volatile("invlpg (%0)" : : "r"(vir_addr) : "memory");
}