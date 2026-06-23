#include<port.h>

void write8(uint8_t data, port_t port)
{
    out8(data, port.portnum);
}

uint8_t read8(port_t port)
{
    return in8(port.portnum);
}

void write8_slow(uint8_t data, port_t port)
{
    out8_slow(data, port.portnum);
}

void write16(uint16_t data, port_t port)
{
    out16(data, port.portnum);
}

uint16_t read16(port_t port)
{
    return in16(port.portnum);
}

void write32(uint32_t data, port_t port)
{
    out32(data, port.portnum);
}

uint32_t read32(port_t port)
{
    return in32(port.portnum);
}