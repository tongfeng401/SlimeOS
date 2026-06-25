#include<terminal.h>

port_t io_port = {0x60};
port_t crtc_index = {0x3D4};
port_t crtc_data = {0x3D5};

size_t last_row_lenth = 0;
size_t cur_row_lenth = 0;
size_t scan_length = 0;

enum vga_color {
	VGA_COLOR_BLACK = 0,
	VGA_COLOR_BLUE = 1,
	VGA_COLOR_GREEN = 2,
	VGA_COLOR_CYAN = 3,
	VGA_COLOR_RED = 4,
	VGA_COLOR_MAGENTA = 5,
	VGA_COLOR_BROWN = 6,
	VGA_COLOR_LIGHT_GREY = 7,
	VGA_COLOR_DARK_GREY = 8,
	VGA_COLOR_LIGHT_BLUE = 9,
	VGA_COLOR_LIGHT_GREEN = 10,
	VGA_COLOR_LIGHT_CYAN = 11,
	VGA_COLOR_LIGHT_RED = 12,
	VGA_COLOR_LIGHT_MAGENTA = 13,
	VGA_COLOR_LIGHT_BROWN = 14,
	VGA_COLOR_WHITE = 15,
};

uint8_t sct[256] = {
    0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', 0, 0, 0, 0,
    'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 0, 'a', 's',
    'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', 0, 0, '\\', 'z', 'x', 'c', 'v',
    'b', 'n', 'm', ',', '.', '/', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

uint8_t vga_entry_color(enum vga_color font_color, enum vga_color background_color)
{
    return font_color | background_color << 4;
}

uint16_t vga_entry(uint8_t ch, uint8_t color)
{
    return ch | color << 8;
}

size_t strlen(const char* str)
{
    size_t len = 0;
    while (str[len])
    {
        len++;
    }
    return len;
}

#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_MEMORY  0xB8000

#define CRTC_H 0x0E
#define CRTC_L 0x0F

size_t terminal_row;
size_t terminal_column;
uint8_t terminal_color;
uint16_t *terminal_buffer = (uint16_t*)VGA_MEMORY;

void terminal_init()
{
    terminal_row = 0;
    terminal_column = 0;
    terminal_color = vga_entry_color(VGA_COLOR_WHITE,VGA_COLOR_BLACK);

    for (size_t y = 0; y < VGA_HEIGHT; y++)
    {
        for (size_t x = 0; x < VGA_WIDTH; x++)
        {
            const size_t index = y * VGA_WIDTH + x;
            terminal_buffer[index] = vga_entry(' ', terminal_color);
        }
        
    }
    
}

void terminal_setcolor(uint8_t color)
{
    terminal_color = color;
}

void terminal_putentryat(uint8_t ch, uint8_t color, size_t x, size_t y)
{
    const size_t index = y * VGA_WIDTH + x;
    terminal_buffer[index] = vga_entry(ch, color);
}

void terminal_scroll()
{
    for (size_t y = 0; y < VGA_HEIGHT - 1; y++)
    {
        for (size_t x = 0; x < VGA_WIDTH; x++)
        {
            const size_t paste_index = y * VGA_WIDTH + x;
            const size_t copy_index = paste_index + VGA_WIDTH;
            terminal_buffer[paste_index] = terminal_buffer[copy_index];
        }
    }

    size_t last_row = VGA_HEIGHT - 1;
    
    for (size_t x = 0; x < VGA_WIDTH; x++)
    {
        const size_t index = last_row * VGA_WIDTH + x;
        terminal_buffer[index] = vga_entry(' ', terminal_color);
    }
    
}

void terminal_setcursor(size_t column, size_t row)
{
    size_t position = row * VGA_WIDTH + column;
    write8(CRTC_H, crtc_index);
    write8((uint8_t)(position >> 8), crtc_data);
    write8(CRTC_L, crtc_index);
    write8((uint8_t)(position & 0xFF), crtc_data);

}

void terminal_putchar(uint8_t ch)
{
    if (ch == '\n')
    {
        terminal_column = 0;
        scan_length = (size_t)-1;
        if (++terminal_row == VGA_HEIGHT)
        {
            terminal_row--;
            terminal_scroll();
        }
        terminal_setcursor(terminal_column, terminal_row);
        return;
    }

    terminal_putentryat(ch, terminal_color, terminal_column, terminal_row);

    if (++terminal_column == VGA_WIDTH)
    {
        terminal_column = 0;
        if (++terminal_row == VGA_HEIGHT)
        {
            terminal_row--;
            terminal_scroll();
        }

    }
    terminal_setcursor(terminal_column, terminal_row);
    
}

void terminal_delchar()
{
    if (scan_length == 0)
    {
        return;
    }
    
    if (terminal_column == 0)
    {
        terminal_column = VGA_WIDTH - 1;
        if (terminal_row-- == 0)
        {
            terminal_row++;
        }

    }
    else
    {
        terminal_column--;
    }
    
    terminal_putentryat(' ', terminal_color, terminal_column, terminal_row);
    terminal_setcursor(terminal_column, terminal_row);
    scan_length--;
    
}


void terminal_write(const char* str, size_t size)
{
    for (size_t i = 0; i < size; i++)
    {
        terminal_putchar(str[i]);
    } 
}

void terminal_print(const char* str)
{
    terminal_write(str, strlen(str));
}

void terminal_print_num(uint32_t num)
{
    if (num == 0)
    {
        terminal_putchar('0');
        return;
    }
    
    char str[32];
    size_t i = 0;
    while (num > 0)
    {
        str[i++] = num % 10;
        num /= 10;
    }
    while (i > 0)
    {
        terminal_putchar('0' + str[--i]);
    }
    
}

void terminal_print_hex(uint32_t num)
{
    if (num == 0)
    {
        terminal_putchar('0');
        return;
    }
    
    char str[32];
    size_t i = 0;
    while (num > 0)
    {
        str[i++] = num % 16;
        num /= 16;
    }
    terminal_print("0x");
    while (i > 0)
    {
        if (str[--i] < 10) terminal_putchar('0' + str[i]);
        else terminal_putchar('A' + (str[i] - 10));
    }
    
}

uint8_t terminal_scan()
{
    uint8_t scan_code = read32(io_port);
        if (scan_code == 0xE)
    {
        terminal_delchar();
        return scan_code;
    }

    if (sct[scan_code] != 0)
    {
        
        
        terminal_putchar(sct[scan_code]);
        scan_length++;
    }
    
    return scan_code;
}