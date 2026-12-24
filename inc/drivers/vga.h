#ifndef VGA_H
#define VAG_H

#include "kernel/stdint.h"
#include "kernel/stdio.h"

#define VGA_BLACK         0x0
#define VGA_BLUE          0x1
#define VGA_GREEN         0x2
#define VGA_CYAN          0x3
#define VGA_RED           0x4
#define VGA_MAGENTA       0x5
#define VGA_BROWN         0x6
#define VGA_LIGHT_GRAY    0x7
#define VGA_DARK_GRAY     0x8
#define VGA_LIGHT_BLUE    0x9
#define VGA_LIGHT_GREEN   0xA
#define VGA_LIGHT_CYAN    0xB
#define VGA_LIGHT_RED     0xC
#define VGA_LIGHT_MAGENTA 0xD
#define VGA_YELLOW        0xE
#define VGA_WHITE         0xF

#define VGA_BLANK         ((uint16_t)' ' | (uint16_t)0x07 << 8)

typedef struct vga_t
{
    uint16_t screen[100][80];
    uint8_t monitor;
    uint8_t ptr[2];
}__attribute__((packed)) vga_t;

uint8_t paint(uint8_t bg, uint8_t fg, uint8_t blink);

void vga_clear(void);

void vga_init(void);

void vga_put(uint8_t character, uint8_t color);

void vga_write(void);

void vga_flush(void);

void vga_enable_cursor(void);

void vga_move_cursor(void);

#endif