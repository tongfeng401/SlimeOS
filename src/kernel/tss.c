#include "kernel/tss.h"

tss_t tss = {0};

void tss_init(void)
{
    tss = (tss_t){0};

    tss.ss0 = 0x10;                 // 内核数据段选择子
    tss.esp0 = (uint32_t)stack_top;            // 以后 Ring 3 陷入内核时用的内核栈顶
    tss.iomap_base = sizeof(tss);   // 无 IO bitmap
}

void tss_load(uint16_t sel)
{
    __asm__ volatile("ltr ax" : : "a"(sel));
}

void tss_set_kernel_stack(uint32_t esp0)
{
    tss.esp0 = esp0;
}

