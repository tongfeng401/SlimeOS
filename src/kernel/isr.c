#include "kernel/isr.h"

static const char *exception_names[32] = {
    "Divide Error\n", "Debug\n", "NMI\n", "Breakpoint\n",
    "Overflow\n", "Bound Range\n", "Invalid Opcode\n", "Device Not Available\n",
    "Double Fault\n", "Coprocessor Segment Overrun\n", "Invalid TSS\n", "Segment Not Present\n",
    "Stack-Segment Fault\n", "General Protection\n", "Page Fault\n", "Reserved\n",
    "x87 Floating Point\n", "Alignment Check\n", "Machine Check\n", "SIMD Floating Point\n",
    "Virtualization\n", "Control Protection\n", "Reserved\n", "Reserved\n",
    "Reserved\n", "Reserved\n", "Reserved\n", "Reserved\n",
    "Hypervisor Injection\n", "VMM Communication\n", "Security\n", "Reserved\n"
};

void isr_dispatch(uint32_t int_no, uint32_t err_code)
{
    if (int_no < 32)
    {
        (void)err_code;
        const uint8_t *name = (int_no < 31) ? exception_names[int_no] : "Unknow";
        kprint("Exception:");
        kprint(name);
        kprint("\n");
        for (;;) cpu_stop();
    }

    uint8_t irq = (uint8_t)(int_no - 32);
    
    switch (irq)
    {
    case 0:
        kernel_process();
        break;
    
    case 1:
        keyboard_scan();
        
    default:
        break;
    }

    pic_send_eoi(irq);
}