#ifndef IO_H
#define IO_H

#include "kernel/stdint.h"

static inline void outb(uint16_t port, uint8_t val)
{
    __asm__ volatile("out %w0, %1" : : "d"(port), "a"(val));
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t ret;
    __asm__ volatile("in %w0, %1" : "=a"(ret) : "d"(port));
    return ret;
}

static inline void outw(uint16_t port, uint16_t val)
{
    __asm__ volatile("out %0, %1" : : "Nd"(port), "a"(val));
}

static inline uint16_t inw(uint16_t port)
{
    uint16_t ret;
    __asm__ volatile("in %0, %1" : "=a"(ret) : "Nd"(port));
    return ret;
}

static inline void outl(uint16_t port, uint32_t val)
{
    __asm__ volatile("out %0, %1" : : "Nd"(port), "a"(val));
}

static inline uint32_t inl(uint16_t port)
{
    uint32_t ret;
    __asm__ volatile("in %0, %1" : "=a"(ret) : "Nd"(port));
    return ret;
}

static inline void io_wait(void)
{
    outb(0x80, 0);
}

#endif