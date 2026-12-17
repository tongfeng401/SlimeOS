#include "kernel/kernel.h"

void kprint(const uint8_t *word)
{
    uint8_t color;
    color = paint(VGA_BLACK, VGA_WHITE, 0);

    for (uint16_t i = 0; i < strlen(word); i++)
    {
        vga_put(word[i], color);
    }
    vga_flush();
}

void kernel_main()
{
    kprint("Hello,SlimeOS!\n");
    gdt_init();
    kprint("gdt loaded successfully!");

    while (1)
    {
        // Kernel main loop
    }
}