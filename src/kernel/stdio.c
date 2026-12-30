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

typedef void (*emit)(uint8_t character);

// uint8_t scan_code_set[0x58] = {
//     0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b',
//     '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
//     0,'a','s','d','f','g','h','j','k','l',';','\'','`',
//     0,'\\','z','x','c','v','b','n','m',',','.','/',0,'*',0,' ',0,
//     0,0,0,0,0,0,0,0,0,0,0,0,'7','8','9','-','4','5','6','+','1','2','3','0','.',
//     0,0,0,0,0
// };

// uint8_t shift_scan_code_set[0x58] = {
//     0,27,'!','@','#','$','%','^','&','*','(',')','_','+','\b',
//     '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',
//     0,'A','S','D','F','G','H','J','K','L',':','\"','~',
//     0,'|','Z','X','C','V','B','N','M','<','>','?',0,'*',0,' ',0,
//     0,0,0,0,0,0,0,0,0,0,0,0,'7','8','9','-','4','5','6','+','1','2','3','0','.',
//     0,0,0,0,0
// };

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

    serial_put(character);
}

size_t strlen(const uint8_t *word)
{
    const uint8_t *p = word;
    while (*p) p++;
    return (size_t)(p - word);
}

uint32_t strcmp(const uint8_t *a, const uint8_t *b)
{
    while (*a && *a == *b)
    {
        a++;b++;
    }
    
    return (uint32_t)(*a - *b);
}

void print(const uint8_t *word)
{
    for (uint16_t i = 0; i < strlen(word); i++)
    {
        putchar(word[i]);
    }
}

void print_uint(uint32_t n, uint8_t base, uint8_t upper)
{
    const char *digits = (upper) ? "0123456789ABCDEF" : "0123456789abcdef";
    char word[16];
    int i = 0;

    if (n == 0)
    {
        putchar('0');
        return;
    }

    while (n)
    {
        word[i] = digits[n % base];
        n /= 10;
        i++;
    }
    
    for (i -= 1; i >= 0; i--)
    {
        putchar(word[i]);
    }
    
}

void print_int(int32_t n, uint8_t base, uint8_t upper)
{
    uint32_t u;

    if (u < 0)
    {
        putchar('-');
        u = (uint32_t)(-(n + 1) - 1u);
    }
    else
    {
        u = (uint32_t)n;
    }
    
    print_uint(u, base, upper);
}

void vformat(uint8_t *word, va_list ap)
{
    while (*word)
    {
        if (*word != '%')
        {
            putchar(*word++);
            continue;
        }
        
        word++;
        if (*word == '\0') break;

        switch (*word)
        {
        case '%':
            putchar('%');
            break;

        case 'c': {
            int c = va_arg(ap, int);      /* char 会被提升为 int */
            putchar((uint8_t)c);
            break;
        }
        
        case 's':
            const char *s = va_arg(ap, const char *);
            print(s);
            break;

        case 'd':
            int32_t d = va_arg(ap, int32_t);
            print_int(d, 10, 0);
            break;

        case 'u':
            uint32_t u = va_arg(ap, uint32_t);
            print_uint(d, 10, 0);
            break;
        
        case 'x':
            uint32_t x = va_arg(ap, uint32_t);
            print_uint(x, 16, 0);
            break;

        case 'X':
            uint32_t X = va_arg(ap, uint32_t);
            print_uint(X, 16, 1);
            break;

        case 'p':
            uint32_t p = va_arg(ap, uint32_t);
            print("0x");
            print_uint(p, 16, 0);
            break;
        
        default:
            putchar('%');
            putchar(*word);
            break;
        }

        word++;
    }
    
}

void printf(const uint8_t *word, ...)
{
    va_list ap;
    va_start(ap, word);
    vformat(word, ap);
    va_end(ap);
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

static void instream_push(uint8_t sc)
{
    if (sc >= 0x59) return;
    uint8_t character;
    // if (is_shift())
    // {
    //     character = shift_scan_code_set[sc];
    // }
    // else
    // {
    //     character = scan_code_set[sc];
    // }

    character = scan_code_handle(sc);
    
    if (character == 0) return;
    
    if (!stream_full(&instream))
    {
        if (character == '\b')
        {
            if (stream_null(&instream)) return;
            instream.head_ptr--;
            putchar(character);
            return;
        }
        
        putchar(character);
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
        // while (is_null()) __asm__ volatile("sti; hlt");
        uint8_t sc = keyboard_read();

        if (sc == 0x1c)
        {
            instream_push(sc);
            break;
        }

        instream_push(sc);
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
static uint8_t instream_full(void) {return stream_full(&instream);}

void scan(uint8_t* word)
{
    uint32_t i = 0;
    // instream_input();
    keyboard_listen(instream_full, instream_push, 0x1c);

    while (!stream_null(&instream))
    {
        word[i] = getchar();
        i++;
    }
    
    word[i - 1] = '\0';
}
