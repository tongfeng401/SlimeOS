#ifndef SERIAL_H
#define SERIAL_H

#include "kernel/stdint.h"
#include "arch/io.h"

#define COM1 0x3f8

void serial_init();

void serial_put(uint8_t ch);

void serial_write(const uint8_t *word);

#endif