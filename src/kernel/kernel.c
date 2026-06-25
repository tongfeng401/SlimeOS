#include<kernel.h>

#if defined(__linux__)
#error "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

#if !defined(__i386__)
#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

void kernel_main(uint32_t addr, uint32_t magic)
{
    if (magic != MULTIBOOT_BOOTLOADER_MAGIC)
    {
        while(1);
    }

    multiboot_info_t *mbi = (multiboot_info_t*)addr;

    uint32_t mem_kb = 0;

    uint64_t mem = 0;

    if (mbi->flags & (1 << 6))
    {
        multiboot_memory_map_t *mmp = (multiboot_memory_map_t*)mbi->mmap_addr;
        uint32_t end = mbi->mmap_addr + mbi->mmap_length;
        while ((uint32_t)mmp < end)
        {
            if (mmp->type == 1)
            {
                mem += mmp->length;
            }
            mmp = (multiboot_memory_map_t*)((uint32_t)mmp + mmp->size +4);
        }
        mem_kb = mem  /1024;
    }
    else if (mbi->flags & 1)
    {
        mem_kb = mbi->mem_lower + mbi->mem_upper;
    }
    else
    {
        mem_kb = 64 * 1024;
    }
    
    
    
    gdt_init();
    gdt_load();
    interruptionManager();
    activate();

    pmm_init(mem_kb);
    uint32_t page_addr = page_init();
    pmm_enable(page_addr);

    heap_init();

    // char* str = (char*)kmalloc(32);

    // if (str)
    // {
    //     str[0] = 'h';
    //     terminal_print(str);
    //     kmfree(str);
    // }
    

    terminal_init();
    terminal_print("Welcome to SlimeOS!\n");
    // terminal_print("Memory: ");
    // terminal_print_num(mem_kb);
    // terminal_print(" KB\n");
    // terminal_print_hex(mbi->mem_upper);
    // terminal_print_hex(mbi->mem_lower);

    while (1);
}