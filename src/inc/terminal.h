#ifndef TERMINAL_H
#define TERMINAL_H

#include<type.h>
#include<port.h>

void terminal_init();
void terminal_setcursor(size_t row, size_t column);
void terminal_putchar(uint8_t ch);
void terminal_print(const char* str);
void terminal_print_num(const uint32_t num);
void terminal_print_hex(const uint32_t num);
uint8_t terminal_scan();

#endif