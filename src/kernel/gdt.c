#include<gdt.h>

gdt_t gdt[4];

gdt_t make_gdt_entry(uint32_t base, uint32_t limit, uint8_t access)
{
    uint8_t flags;
    
    if (limit <= 0xFFFFF)
    {
        flags = GDT_FLAG_SIZE_32;
    }
    else
    {
        flags = GDT_FLAG_GRANULARITY | GDT_FLAG_SIZE_32;
        limit = ((limit + 0xFFF) >> 12) - 1;
        if (limit > 0xFFFFF) limit = 0xFFFFF;
    }
    
    gdt_t gdt_entry;
    gdt_entry.base_l = (uint16_t)base;
    gdt_entry.base_m = (uint8_t)(base >> 16);
    gdt_entry.base_h = (uint8_t)(base >> 24);
    gdt_entry.limit_l = (uint16_t)limit;
    gdt_entry.flag_limit_h = (uint8_t)(((flags & 0xF) << 4) | ((limit >> 16) & 0xF));
    gdt_entry.access = access;
    return gdt_entry;
}

uint32_t base(gdt_t entry)
{
    uint8_t* target = (uint8_t*)&entry;
    uint32_t result = target[7];
    result = (result << 8) | target[4];
    result = (result << 8) | target[3];
    result = (result << 8) | target[2];
    return result;
}

uint32_t limit(gdt_t entry)
{
    uint8_t* target = (uint8_t*)&entry;
    uint32_t result = target[6] & 0xF;
    result = (result << 8) | target[1];
    result = (result << 8) | target[0];
    return result;
}

uint32_t limit(gdt_t entry);

gdt_t make_gdt_null_entry()
{
    return make_gdt_entry(0, 0, 0);
}

gdt_t make_gdt_unused_entry()
{
    return make_gdt_entry(0, 0, 0);
}

gdt_t make_gdt_kernel_code_entry()
{
    return make_gdt_entry(0, 64*1024*1024, GDT_ACCESS_KERNEL_CODE);
}

gdt_t make_gdt_kernel_data_entry()
{
    return make_gdt_entry(0, 64*1024*1024, GDT_ACCESS_KERNEL_DATA);
}

gdt_t make_gdt_user_code_entry()
{
    return make_gdt_entry(0, 64*1024*1024, GDT_ACCESS_USER_CODE);
}

gdt_t make_gdt_user_data_entry()
{
    return make_gdt_entry(0, 64*1024*1024, GDT_ACCESS_USER_DATA);
}

void gdt_init()
{
    gdt[0] = make_gdt_null_entry();
    gdt[1] = make_gdt_unused_entry();
    gdt[2] = make_gdt_kernel_code_entry();
    gdt[3] = make_gdt_kernel_data_entry();
}

void gdt_load()
{
    gdtr_t gdtr;
    gdtr.base = (uint32_t)gdt;
    gdtr.limit = (uint16_t)sizeof(gdt) - 1;
    __asm__ volatile("lgdt (%0)"::"r"(&gdtr):"memory");
}