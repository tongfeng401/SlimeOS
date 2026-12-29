#include "kernel/stdio.h"

static uint8_t is_stop;

iostream outstream = {
    .head_ptr = 0,
    .tail_ptr = 0
};

iostream instream = {
    .head_ptr = 0,
    .tail_ptr = 0
};

uint8_t scan_code_set[0x58] = {
    0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0,'a','s','d','f','g','h','j','k','l',';','\'','`',
    0,'\\','z','x','c','v','b','n','m',',','.','/',0,'*',0,' ',0,
    0,0,0,0,0,0,0,0,0,0,0,0,'7','8','9','-','4','5','6','+','1','2','3','0','.',
    0,0,0,0,0
};

uint8_t shift_scan_code_set[0x58] = {
    0,27,'!','@','#','$','%','^','&','*','(',')','_','+','\b',
    '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',
    0,'A','S','D','F','G','H','J','K','L',':','\"','~',
    0,'|','Z','X','C','V','B','N','M','<','>','?',0,'*',0,' ',0,
    0,0,0,0,0,0,0,0,0,0,0,0,'7','8','9','-','4','5','6','+','1','2','3','0','.',
    0,0,0,0,0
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

uint8_t read(iostream *stream)
{
    uint8_t c;
    c = 0;
    if (!stream_null(stream))
    {
        c = stream->buffer[stream->tail_ptr];
        stream->tail_ptr++;
        if (stream->tail_ptr == 512) stream->tail_ptr = 0;
    }
    
    return c;
}

static void instream_push(void)
{
    uint8_t sc = keyboard_read();
    if (sc >= 0x59) return;
    uint8_t character;
    if (is_shift())
    {
        character = shift_scan_code_set[sc];
    }
    else
    {
        character = scan_code_set[sc];
    }
    
    if (character == 0) return;
    
    putchar(character);
    if (!stream_full(&instream))
    {
        if (character == '\n') is_stop = 1;
        instream.buffer[instream.head_ptr] = character;
        instream.head_ptr++;
        if (instream.head_ptr == 512) instream.head_ptr = 0;
    }
}

void instream_input(void)
{
    keyboard_clear();
    is_stop = 0;

    while (!stream_full(&instream) && !is_stop)
    {
        while (is_null()) __asm__ volatile("sti; hlt");
        instream_push();
    }

}

uint8_t getchar(void)
{
    uint8_t ch;
    
    if (!stream_full(&instream))
    {
        ch = instream.buffer[instream.tail_ptr];
        instream.tail_ptr++;
    }

    return ch;
}

void scan(uint8_t* word)
{
    uint32_t i = 0;
    instream_input();

    while (!stream_null(&instream))
    {
        word[i] = getchar();
        i++;
    }
    
    word[i - 1] = '\0';
}
