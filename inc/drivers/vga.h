#ifndef VGA_H
#define VGA_H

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
}__attribute__((packed)) vga_t; // vga_t 是一个结构体类型，包含一个 100x80 的屏幕缓冲区（screen），一个用于表示显示器的 8 位变量（monitor），以及一个 2 字节的指针数组（ptr）。该结构体使用 __attribute__((packed)) 指令进行紧凑存储，以减少内存对齐的填充。

uint8_t paint(uint8_t bg, uint8_t fg, uint8_t blink); // paint 函数用于设置文本的背景色和前景色，并可以选择是否启用闪烁效果。该函数接受三个参数：bg 表示背景色，fg 表示前景色，blink 表示是否启用闪烁。
void vga_clear(void);
void vga_init(void);
void vga_put(uint8_t character, uint8_t color);
void vga_write(void);
void vga_flush(void);
void vga_enable_cursor(void);
void vga_move_cursor(void);

#endif