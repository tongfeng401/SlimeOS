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

void kernel_main(uint32_t magic, uint32_t info)
{
    serial_init();
    vga_init();
    kprint("serial loaded successfully!\n");
    kprint("vga loaded successfully!\n");
    gdt_init();
    kprint("gdt loaded successfully!\n");
    idt_init();
    kprint("idt loaded successfully!\n");
    pic_init();
    kprint("pic loaded successfully!\n");
    pit_init(100);
    kprint("pit loaded successfully!\n");
    pic_clear_mask(0x00);
    print("Hello,SlimeOS!\n");

    __asm__ volatile("sti");
    while (1)
    {
        __asm__ volatile("hlt");
    }
}

void kernel_process(void)
{
    vga_write();
    vga_flush();
}