#ifndef PIT_H
#define PIT_H

#include "kernel/stdint.h"
#include "arch/io.h"
#include "drivers/pic.h"

#define PIT_CH0 0x40
#define PIT_CH1 0x41
#define PIT_CH2 0x42
#define PIT_CMD 0x43
#define PIT_BASE 1193182u

void pit_init(uint32_t freq);

#endif