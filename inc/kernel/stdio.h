#ifndef STDIO_H
#define STDIO_H

#include "kernel/stdint.h"
#include "drivers/serial.h"
#include "drivers/key_board.h"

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
void print(const uint8_t *word);
uint8_t read(iostream *stream);
void instream_input(void);
uint8_t getchar(void);
void scan(uint8_t* word);

#endif