#ifndef IDT_H
#define IDT_H

#include "kernel/stdint.h"

typedef struct idt_entry
{
    uint16_t offset_lo;
    uint16_t selector;
    uint8_t zero;
    uint8_t type_attributes;
    uint16_t offset_hi;
}__attribute__((packed)) idt_t;

typedef struct idt_ptr_t
{
    uint16_t limit;
    uintptr_t offset;
}__attribute__((packed)) idt_ptr_t;

idt_t create_idt_t(uint32_t offset, uint32_t selector, uint8_t type_attributes);
idt_t create_null_idt_t(void);
idt_ptr_t create_idt_ptr_t(idt_t idt[], uint32_t count);
void idt_flush(idt_ptr_t *idt_ptr);
void idt_init(void);

#endif