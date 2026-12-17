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

void vga_put(uint8_t character, uint8_t color)
{
    uint16_t c = (uint16_t)character | (uint16_t)color << 8;
    switch (character)
    {
    case '\n':
        vga.ptr[0] = 0;
        vga.ptr[1]++;
        break;
    
    default:
        vga.screen[vga.ptr[0]][vga.ptr[1]] = c;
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
    if (vga.ptr[1] >= 100 - 1)
    {
    }
}

void vga_write(void)
{
    uint16_t c;
    uint8_t color;
    color = paint(VGA_BLACK, VGA_WHITE, 0);

    while (1)
    {
        c = read_out();
        if (!(c >> 8)) break;
        vga_put((uint8_t)c, color);
    }
    
    
}

void vga_flush(void)
{
    for (uint8_t col = 0; col < 80; col++)
    {
        for (uint8_t row = 0; row < 25; row++)
        {
            pvga[row * 80 + col] = vga.screen[col][vga.monitor + row];
        }
    }
}
