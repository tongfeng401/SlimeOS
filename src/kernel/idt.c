#include "kernel/idt.h"

extern void (*isr_table[32])(void);

extern void isr0(void);     extern void isr1(void);     extern void isr2(void);     extern void isr3(void);
extern void isr4(void);     extern void isr5(void);     extern void isr6(void);     extern void isr7(void);
extern void isr8(void);     extern void isr9(void);     extern void isr10(void);    extern void isr11(void);
extern void isr12(void);    extern void isr13(void);    extern void isr14(void);    extern void isr15(void);
extern void isr16(void);    extern void isr17(void);    extern void isr18(void);    extern void isr19(void);
extern void isr20(void);    extern void isr21(void);    extern void isr22(void);    extern void isr23(void);
extern void isr24(void);    extern void isr25(void);    extern void isr26(void);    extern void isr27(void);
extern void isr28(void);    extern void isr29(void);    extern void isr30(void);    extern void isr31(void);

idt_t idt[256];

idt_t create_idt_t(uint32_t offset, uint32_t selector, uint8_t type_attributes)
{
    idt_t tmp;
    tmp.offset_hi = (uint16_t)(offset >> 16);
    tmp.offset_lo = (uint16_t)(offset & 0xffff);
    tmp.selector = selector;
    tmp.type_attributes = type_attributes;
    tmp.zero = 0;
    return tmp;
}

idt_ptr_t create_idt_ptr_t(idt_t idt[], uint32_t count)
{
    idt_ptr_t tmp_ptr;
    tmp_ptr.offset = (uintptr_t)idt;
    tmp_ptr.limit = (uint16_t)(sizeof(idt_t) * count - 1);
    return tmp_ptr;
}

void idt_flush(idt_ptr_t *idt_ptr)
{
    __asm__ volatile("lidt [%0]" : : "r"(idt_ptr));
}

void idt_init(void)
{
    void (*stubs[32])(void) = {
        isr0,  isr1,  isr2,  isr3,  isr4,  isr5,  isr6,  isr7,
        isr8,  isr9,  isr10, isr11, isr12, isr13, isr14, isr15,
        isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23,
        isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31
    };
    for (size_t i = 0; i < 32; i++) idt[i] = create_idt_t((uint32_t)stubs[i], 0x08, 0x8e);
    idt_ptr_t idt_ptr = create_idt_ptr_t(idt, 256);
    idt_flush(&idt_ptr);
}
