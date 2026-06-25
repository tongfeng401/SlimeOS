#ifndef PMM_H
#define PMM_H

#include<type.h>

#define BITMAP_MAX_SIZE (1024UL * 1024)
#define PAGE_SIZE       (4ULL * 1024)
#define MEMORY_MAX_SIZE (BITMAP_MAX_SIZE * PAGE_SIZE * 8ULL)
#define PAGE_MAX_COUNT  ((MEMORY_MAX_SIZE / PAGE_SIZE) + 7)

extern char _kernel_start[], _kernel_end[];
extern uint32_t page_pd_addr;

typedef struct page_entry
{
    uint32_t present         : 1;
    uint32_t rw              : 1;   // 读写
    uint32_t us              : 1;   // 用户/超级用户
    uint32_t write_through   : 1;
    uint32_t cache_disable   : 1;
    uint32_t accessed        : 1;   // 已访问
    uint32_t dirty           : 1;   // 已写入
    uint32_t page_size       : 1;   // 页目录: 0=4KB, 1=4MB; 页表: 保留
    uint32_t global          : 1;
    uint32_t available       : 3;
    uint32_t frame           : 20;  // 物理页框号
}__attribute__((packed)) page_entry_t;


void pmm_set_page(uint32_t page);
void pmm_clear_page(uint32_t page);
uint8_t pmm_test_page(uint32_t page);

uint32_t pmm_alloc_page();
void pmm_free_page(uint32_t addr);

void pmm_init(uint32_t memory_kb);
uint32_t page_init();
void pmm_enable(uint32_t page_dir_phys);

void map_page(uint32_t vir_addr, uint32_t phy_addr, uint32_t flag);

#endif