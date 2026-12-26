#ifndef KERNEL_H
#define KERNEL_H

#include "kernel/gdt.h"
#include "kernel/idt.h"
#include "kernel/stdio.h"
#include "drivers/vga.h"
#include "drivers/serial.h"
#include "drivers/pic.h"
#include "drivers/pit.h"

void kprint(const uint8_t *word);
void cpu_stop(void);
void kernel_process(void);

#endif