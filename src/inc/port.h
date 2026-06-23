#ifndef PORT_H
#define PORT_H

#include<type.h>

static inline void out8(uint8_t data, uint16_t portnum)
{
    __asm__ volatile("outb %0, %1"::"a"(data), "Nd"(portnum));
}

static inline void out8_slow(uint8_t data, uint16_t portnum)
{
    __asm__ volatile("outb %0, %1\njmp 1f\n1:"::"a"(data), "Nd"(portnum));
}

static inline uint8_t in8( uint16_t portnum)
{
    uint8_t result;
    __asm__ volatile("inb %1, %0":"=a"(result): "Nd"(portnum));
    return result;
}

static inline void out16(uint16_t data, uint16_t portnum)
{
    __asm__ volatile("outw %0, %1"::"a"(data), "Nd"(portnum));
}

static inline uint16_t in16( uint16_t portnum)
{
    uint16_t result;
    __asm__ volatile("inw %1, %0":"=a"(result): "Nd"(portnum));
    return result;
}

static inline void out32(uint32_t data, uint16_t portnum)
{
    __asm__ volatile("outl %0, %1"::"a"(data), "Nd"(portnum));
}

static inline uint32_t in32( uint16_t portnum)
{
    uint32_t result;
    __asm__ volatile("inl %1, %0":"=a"(result): "Nd"(portnum));
    return result;
}

typedef struct
{
    uint16_t portnum;
} port_t;

void write8(uint8_t data, port_t port);
uint8_t read8(port_t port);

void write8_slow(uint8_t data, port_t port);

void write16(uint16_t data, port_t port);
uint16_t read16(port_t port);

void write32(uint32_t data, port_t port);
uint32_t read32(port_t port);

#endif