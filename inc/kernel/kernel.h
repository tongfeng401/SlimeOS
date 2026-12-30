#ifndef KERNEL_H
#define KERNEL_H

#include "kernel/multiboot.h"
#include "kernel/mmap.h"
#include "kernel/gdt.h"
#include "kernel/idt.h"
#include "kernel/stdio.h"
#include "drivers/vga.h"
#include "drivers/serial.h"
#include "drivers/pic.h"
#include "drivers/pit.h"
#include "drivers/key_board.h"
#include "kernel/pmm.h"
#include "kernel/paging.h"
#include "kernel/heap.h"
#include "kernel/tss.h"
#include "kernel/shell.h"

extern uint32_t multiboot_info_addr;
extern uint8_t  stack_bottom[];
extern uint8_t  stack_top[];
extern uint8_t  stack_guard_page[];


void kprint(const uint8_t *word);
void kprint_hex(uint32_t v);
void cpu_stop(void);
void kernel_process(void);

#endif