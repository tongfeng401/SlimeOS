#ifndef KERNEL_H
#define KERNEL_H

#include "kernel/gdt.h"
#include "kernel/stdio.h"
#include "drivers/vga.h"

void kprint(const uint8_t *word);

#endif