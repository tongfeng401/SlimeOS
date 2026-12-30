#ifndef STDIO_H
#define STDIO_H

#include "kernel/stdint.h"
#include "drivers/serial.h"
#include "drivers/key_board.h"
#include "kernel/stdarg.h"

typedef struct stream
{
    uint8_t buffer[512];
    uint16_t head_ptr;
    uint16_t tail_ptr;
}__attribute__((packed)) iostream;

extern iostream outstream;
extern iostream instream;

uint8_t stream_null(const iostream *stream);
uint8_t stream_full(const iostream *stream);
void putchar(uint8_t character);
size_t strlen(const uint8_t *word);
uint32_t strcmp(const uint8_t *a, const uint8_t *b);
void print(const uint8_t *word);
void print_uint(uint32_t n, uint8_t base, uint8_t upper);
void print_int(int32_t n, uint8_t base, uint8_t upper);
void vformat(uint8_t *word, va_list va);
void printf(const uint8_t *word, ...);
uint8_t read(iostream *stream);
void instream_input(void);
uint8_t getchar(void);
void scan(uint8_t* word);

#endif