#ifndef KERNEL_H
#define KERNEL_H

#include<type.h>
#include<gdt.h>
#include<port.h>
#include<interrupts.h>

void terminal_init();
void terminal_print(const char* str);

#endif