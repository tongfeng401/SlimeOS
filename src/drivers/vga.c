#include "drivers/vga.h"

vga_t vga = {
    .monitor = 0,
    .ptr = {0, 0}
};

volatile uint16_t *pvga = (volatile uint16_t*)0xb8000;

uint8_t paint(uint8_t bg, uint8_t fg, uint8_t blink)
{
    return ((blink << 7) | (bg << 4) | fg);
}

void vga_clear(void)
{
    for (uint8_t i = 0; i < 100; i++)
    {
        for (uint8_t j = 0; j < 80; j++)
        {
            vga.screen[i][j] = VGA_BLANK;
        }
        
    }
    
}

void vga_init(void)
{
    vga_clear();
    vga_flush();
    vga_enable_cursor();
}

void vga_put(uint8_t character, uint8_t color)
{
    uint16_t c = (uint16_t)character | (uint16_t)color << 8;
    switch (character)
    {
    case '\n':
        vga.ptr[0] = 0;
        vga.ptr[1]++;
        break;
    
    case '\b':
        vga.ptr[0]--;
        vga.screen[vga.ptr[1]][vga.ptr[0]] = 0;
        break;
    
    default:
        vga.screen[vga.ptr[1]][vga.ptr[0]] = c;
        if (vga.ptr[0] < 80 - 1)
        {
            vga.ptr[0]++;
        }
        else
        {
            vga.ptr[0] = 0;
            vga.ptr[1]++;
        }
        break;
    }
    if (vga.ptr[1] - vga.monitor >= 25)
    {
        vga.monitor++;
    }

    if (vga.ptr[1] >= 100 - 1)
    {
    }
}

void vga_write(void)
{
    uint8_t c;
    uint8_t color;
    color = paint(VGA_BLACK, VGA_WHITE, 0);

    while (1)
    {
        if (stream_null(&outstream)) break;

        if (!stream_null(&outstream))
        {
            c = read(&outstream);
        }


        vga_put(c, color);
    }
}

void vga_flush(void)
{
    for (uint8_t col = 0; col < 80; col++)
    {
        for (uint8_t row = 0; row < 25; row++)
        {
            pvga[row * 80 + col] = vga.screen[vga.monitor + row][col];
        }
    }

    vga_move_cursor();
}

void vga_enable_cursor(void)
{
    outb(0x3d4, 0x0a);
    uint8_t start = inb(0x3d5) & 0x1f;
    outb(0x3d5, start & ~0x20);
    outb(0x3D4, 0x0b);
    outb(0x3D5, 0x0f);   // end scanline = 15，形成一条底线光标
}

void vga_move_cursor(void)
{
    uint16_t pos = (uint16_t)(vga.ptr[1] - vga.monitor) * 80 + (uint16_t)vga.ptr[0];

    outb(0x3d4, 0x0e);
    outb(0x3d5, (uint8_t)(pos >> 8));

    outb(0x3d4, 0x0f);
    outb(0x3d5, (uint8_t)(pos & 0xff));
}


