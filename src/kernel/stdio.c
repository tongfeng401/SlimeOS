#include "kernel/stdio.h"

iostream outstream = {
    .head_ptr = 0,
    .tail_ptr = 0
};

uint8_t stream_null(const iostream *stream)
{
    return stream->head_ptr == stream->tail_ptr;
}

uint8_t stream_full(const iostream *stream)
{
    return (stream->head_ptr + 1) % 512 == stream->tail_ptr;
}

void putchar(uint8_t character)
{
    if (!stream_full(&outstream))
    {
        outstream.buffer[outstream.head_ptr] = character;
        outstream.head_ptr++;
        if (outstream.head_ptr == 512) outstream.head_ptr = 0;
    }
}

size_t strlen(const uint8_t *word)
{
    const uint8_t *p = word;
    while (*p) p++;
    return (size_t)(p - word);
}

void print(const uint8_t *word)
{
    for (uint16_t i = 0; i < strlen(word); i++)
    {
        putchar(word[i]);
        serial_put(word[i]);
    }
}

uint16_t read_out(void)
{
    uint8_t c;
    uint8_t flag;
    c = 0;
    if (!stream_null(&outstream))
    {
        flag = 1;
        c = outstream.buffer[outstream.tail_ptr];
        outstream.tail_ptr++;
        if (outstream.tail_ptr == 512) outstream.tail_ptr = 0;
    }
    else
    {
        flag = 0;
    }
    
    return ((uint16_t)flag << 8) | c;
}

