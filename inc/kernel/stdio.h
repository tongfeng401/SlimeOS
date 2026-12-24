#ifndef STDIO_H
#define STDIO_H

#include "kernel/stdint.h"
#include "drivers/serial.h"

typedef struct stream
{
    uint8_t buffer[512];
    uint16_t head_ptr;
    uint16_t tail_ptr;
}__attribute__((packed)) iostream;

uint8_t stream_null(const iostream *stream);

uint8_t stream_full(const iostream *stream);

void putchar(uint8_t character);

size_t strlen(const uint8_t *word);

void print(const uint8_t *word);

uint16_t read_out(void);

#endif