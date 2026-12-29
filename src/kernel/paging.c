#include "kernel/paging.h"

extern uint8_t stack_guard_page[];
static uint32_t *page_dir;

static uint32_t* get_or_creat_pt(uint32_t addr)
{
    uint32_t dir_idx = addr >> 22;

    if (!(page_dir[dir_idx] & PTE_P))
    {
        uint32_t pg_addr = pmm_alloc_page();
        page_dir[dir_idx] = pg_addr | PTE_P | PTE_RW;
        uint32_t *pg = (uint32_t*)pg_addr;
        for (uint32_t i = 0; i < 1024; i++) pg[i] = 0;
    }
    return (uint32_t *)(page_dir[dir_idx] & ~0xFFFu);
}

void paging_init(uint32_t max_phy)
{
    page_dir = (uint32_t*)pmm_alloc_page();
    for (uint32_t i = 0; i < 1024; i++) page_dir[i] = 0;

    uint32_t end = (max_phy + 0x3fffffu) & ~0x3fffffu;

    for (uint32_t addr = 0; addr < end; addr += 0x400000)
    {
        uint32_t pg_phy = pmm_alloc_page();
        uint32_t *pg = (uint32_t*)pg_phy;
        for (size_t i = 0; i < 1024; i++) pg[i] = (addr + i * 4096) | PTE_P | PTE_RW;
        page_dir[addr >> 22] = pg_phy | PTE_P | PTE_RW;
    }
    
    uint32_t stack_guard = (uint32_t)stack_guard_page;
    uint32_t *pg = get_or_creat_pt(stack_guard);
    pg[(stack_guard >> 12) & 0x3FF] &= ~PTE_P;

    __asm__ volatile("mov cr3, %0" : : "r"(page_dir));
    uint32_t cr0;
    __asm__ volatile("mov %0, cr0" : "=r"(cr0));
    cr0 |= 0x80000000u;
    __asm__ volatile("mov cr0, %0" : : "r"(cr0));

    make_user_page();
}

void vmm_map_page(uint32_t va, uint32_t pa, uint32_t flags)
{
    uint16_t pdi = va >> 22;
    uint16_t pti = (va >> 12) & 0x3ff;

    if (!(page_dir[pdi] & PTE_P))
    {
        uint32_t pg_a = pmm_alloc_page();
        uintptr_t *pg = (uintptr_t*)pg_a;
        for (uint32_t i = 0; i < 1024; i++) pg[i] = 0;
        page_dir[pdi] = pg_a | PTE_P | PTE_RW | PTE_US;
    }
    
    uintptr_t *pg = (uintptr_t*)(page_dir[pdi] & ~0xfffu);
    pg[pti] = pa | flags;

    __asm__ volatile("invlpg [%0]" : : "r"(va) : "memory");
}

void make_user_page(void)
{
    uint32_t code_p = pmm_alloc_page();
    uint32_t stack_p = pmm_alloc_page();

    vmm_map_page(USER_VA_BASE,          code_p,  PTE_P | PTE_RW | PTE_US);
    vmm_map_page(USER_VA_BASE + 0x1000, stack_p, PTE_P | PTE_RW | PTE_US);

    uint8_t user_code[] = {
    0xB8, 0x02, 0x00, 0x00, 0x00,   /* mov eax, 2 */
    0xCD, 0x80,                     /* int 0x80 */
    0xEB, 0xFE                      /* jmp $ */
    };

    /* 通过物理地址直接写（内核恒等映射可访问） */
    uint8_t *p = (uint8_t *)code_p;
    for (uint32_t i = 0; i < sizeof(user_code); i++)
        p[i] = user_code[i];
}