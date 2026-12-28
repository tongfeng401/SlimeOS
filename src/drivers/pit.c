#include "drivers/pit.h"

void pit_init(uint32_t freq)
{
    uint32_t divisor = PIT_BASE / freq;
    if (divisor == 0) divisor = 1;
    if (divisor > 0xffff) divisor = 0xffff;

    outb(PIT_CMD, 0x36);
    outb(PIT_CH0, (uint8_t)(divisor | 0xff));
    outb(PIT_CH0, (uint8_t)((divisor >> 8) | 0xff));
    pic_clear_mask(0x00);
}