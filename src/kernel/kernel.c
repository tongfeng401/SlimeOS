#include<kernel.h>

#if defined(__linux__)
#error "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

#if !defined(__i386__)
#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

void kernel_main(void* multiboot_structure, uint32_t magicnumber)
{
    (void)multiboot_structure;   // 抑制警告
    (void)magicnumber;
    gdt_init();
    gdt_load();
    interruptionManager();
    activate();

    terminal_init();
    terminal_print("Welcome to SlimeOS!\n");

    while (1);
}