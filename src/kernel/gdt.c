#include "kernel/gdt.h"

gdt_t gdt[6];

gdt_t create_gdt_t(uint32_t base, uint32_t limit, uint8_t access, uint8_t flag)
{
    gdt_t tmp_gdt_t;
    tmp_gdt_t.base_low = (uint16_t)(base & 0xffff);
    tmp_gdt_t.base_mid = (uint8_t)(base >> 16 & 0xff);
    tmp_gdt_t.base_high = (uint8_t)(base >> 24 & 0xff);
    tmp_gdt_t.limit_low = (uint16_t)(limit & 0xffff);
    tmp_gdt_t.limit_high = (uint8_t)(limit >> 16 & 0xf);
    tmp_gdt_t.access = access;
    tmp_gdt_t.flags = flag & 0xf;
    return tmp_gdt_t;
}

gdt_t create_null_gdt_t(void)
{
    return create_gdt_t(0, 0, 0, 0);
}

gdt_ptr_t create_gdt_ptr_t(gdt_t gdt[], uint32_t count)
{
    gdt_ptr_t tmp_ptr;
    tmp_ptr.address = (uintptr_t)gdt;
    tmp_ptr.limit = (uint16_t)(sizeof(gdt_t) * count - 1);
    return tmp_ptr;
}

void gdt_init(void)
{
    gdt[0] = create_null_gdt_t();
    gdt[1] = create_gdt_t(0, 0xfffff, 0x9a, 0xc);
    gdt[2] = create_gdt_t(0, 0xfffff, 0x92, 0xc);
    gdt[3] = create_gdt_t(0, 0xfffff, 0xfa, 0xc);
    gdt[4] = create_gdt_t(0, 0xfffff, 0xf2, 0xc);
    gdt[5] = create_gdt_t((uint32_t)&tss, sizeof(tss) - 1, 0x89, 0x0);
    gdt_ptr_t gdt_ptr = create_gdt_ptr_t(gdt, 6);
    gdt_flush(&gdt_ptr);
}
