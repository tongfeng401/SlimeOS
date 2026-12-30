#include "drivers/serial.h"

void serial_init()
{
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xc7);
    outb(COM1 + 4, 0x0b);
}

static int serial_tx_empty(void)
{
    return inb(COM1 + 5) & 0x20;
}

void serial_put(uint8_t ch)
{
    while (!serial_tx_empty());
    outb(COM1, ch);
    if (ch == '\b')
    {
        outb(COM1, ' ');
        outb(COM1, ch);
    }
}

void serial_write(const uint8_t *word)
{
    while (*word) serial_put(*word++);
}
