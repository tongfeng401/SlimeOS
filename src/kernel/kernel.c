#include "kernel.h"

void kernel_main()
{
    gdt_init();

    while (1)
    {
        // Kernel main loop
    }
}