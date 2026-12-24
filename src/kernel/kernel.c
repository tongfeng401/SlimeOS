#include "kernel/kernel.h"

extern uint32_t stack_guard_magic;
extern uint8_t  stack_bottom[];
extern uint8_t  stack_top[];

void kprint(const uint8_t *word)
{
    uint8_t color;
    color = paint(VGA_BLACK, VGA_WHITE, 0);

    for (uint16_t i = 0; i < strlen(word); i++)
    {
        vga_put(word[i], color);
        serial_put(word[i]);
    }
    vga_flush();
}

void cpu_stop(void)
{
    __asm__ volatile("cli; hlt");
}

void kernel_main()
{
    serial_init();
    vga_init();
    kprint("Hello,SlimeOS!\n");
    gdt_init();
    kprint("gdt loaded successfully!\n");
    idt_init();
    kprint("idt loaded successfully!\n");
    int a=1/0;

    while (1)
    {
        // Kernel main loop
    }
}