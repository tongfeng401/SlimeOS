#include "kernel/isr.h"

/*
[0]  ds
[1]  edi  [2] esi  [3] ebp  [4] esp_dummy
[5]  ebx  [6] edx  [7] ecx  [8] eax
[9]  int_no
[10] err_code
[11] eip  [12] cs   [13] eflags
[14] user_esp  [15] user_ss   （仅 Ring3 进入时存在）
*/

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

void isr_dispatch(uint32_t *frame)
{
    uint32_t int_no = frame[9];
    uint32_t err_code = frame[10];
    if (int_no < 32)
    {
        (void)err_code;
        const uint8_t *name = (int_no < 31) ? exception_names[int_no] : "Unknow";
        kprint("Exception:");
        kprint(name);
        kprint("\n");
        for (;;) cpu_stop();
    }

    if (int_no >= 32 && int_no < 48)
    {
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

    if (int_no == 0x80)
    {
        uint32_t sys_call = frame[8];
        uint32_t arg1 = frame[5];
        uint32_t arg2 = frame[6];
        uint32_t arg3 = frame[7];


        if (sys_call == 2) {            /* exit */
            print("enter userland successful.");
            vga_write();
            vga_flush();
            for (;;) __asm__ volatile("cli; hlt");
        }

        frame[8] = -1;
        return;
    }
    
}