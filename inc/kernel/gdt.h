#ifndef GDT_H
#define GDT_H

#include "kernel/stdint.h"
#include "kernel/tss.h"

typedef struct gdt_entry{
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_mid;
    uint8_t access;
    uint8_t limit_high  : 4;
    uint8_t flags       : 4;
    uint8_t base_high;
}__attribute__((packed)) gdt_t;

typedef struct gdt_ptr{
    uint16_t limit;
    uintptr_t address;
}__attribute__((packed)) gdt_ptr_t;

gdt_t create_gdt_t(uint32_t base, uint32_t limit, uint8_t access, uint8_t flag);

gdt_ptr_t create_gdt_ptr_t(gdt_t gdt[], uint32_t count);

void gdt_flush(gdt_ptr_t *gdt_ptr);

void gdt_init(void);

#endif // GDT_H