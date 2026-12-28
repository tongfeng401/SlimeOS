#include "kernel/kernel.h"

extern uint8_t  stack_bottom[];
extern uint8_t  stack_top[];
extern uint8_t  stack_guard_page[];
uint32_t multiboot_info_addr;
uint32_t max_phy;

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

void kernel_main(uint32_t magic, uint32_t info_addr)
{
    serial_init();
    vga_init();
    kprint("serial loaded successfully!\n");
    kprint("vga loaded successfully!\n");

    if (magic != MULTIBOOT_BOOTLOADER_MAGIC)
    {
        kprint("bad multiboot magic\n");
        cpu_stop();
    }

    multiboot_info_addr = info_addr;
    parse_mmap(info_addr);
    max_phy = calc_max_phy();
    
    gdt_init();
    kprint("gdt loaded successfully!\n");
    idt_init();
    kprint("idt loaded successfully!\n");
    pic_init();
    kprint("pic loaded successfully!\n");
    pit_init(120);
    kprint("pit loaded successfully!\n");
    pmm_init();
    kprint("pmm loaded successfully!\n");
    heap_init();
    paging_init(max_phy);
    kprint("paging enable!\n");
    keyboard_init();
    print("Hello,SlimeOS!\n");
    scan();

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