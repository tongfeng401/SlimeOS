#ifndef IO_H
#define IO_H

#include "kernel/stdint.h"

// outb 是一个静态内联函数，用于将一个 8 位的值 val 输出到指定的 I/O 端口 port。该函数使用内联汇编指令实现，确保在执行时直接与硬件进行交互。
static inline void outb(uint16_t port, uint8_t val)
{
    __asm__ volatile("out %w0, %1" : : "d"(port), "a"(val));
}

// inb 是一个静态内联函数，用于从指定的 I/O 端口读取一个字节的数据。它使用内联汇编指令 in 来执行读取操作，并返回读取到的字节值。
static inline uint8_t inb(uint16_t port)
{
    uint8_t ret;
    __asm__ volatile("in %w0, %1" : "=a"(ret) : "d"(port));
    return ret;
}

// outw 是一个静态内联函数，用于将一个 16 位的值写入指定的 I/O 端口。它使用内联汇编指令 out 来实现这一功能，确保在执行时不会产生任何副作用。
static inline void outw(uint16_t port, uint16_t val)
{
    __asm__ volatile("out %0, %1" : : "Nd"(port), "a"(val));
}

// inw 是一个静态内联函数，用于从指定的 I/O 端口读取一个 16 位无符号整数。它使用内联汇编指令 in 来执行读取操作，并返回读取的值。
static inline uint16_t inw(uint16_t port)
{
    uint16_t ret;
    __asm__ volatile("in %0, %1" : "=a"(ret) : "Nd"(port));
    return ret;
}

// outl 是一个静态内联函数，用于将一个 32 位的值写入指定的 I/O 端口。它使用内联汇编指令 out 来实现这一功能，确保在执行时能够直接与硬件进行交互。
static inline void outl(uint16_t port, uint32_t val)
{
    __asm__ volatile("out %0, %1" : : "Nd"(port), "a"(val));
}

// inl 是一个静态内联函数，用于从指定的 I/O 端口读取 32 位无符号整数。它使用内联汇编指令 in 来执行读取操作，参数 port 是一个 16 位无符号整数，表示要读取的端口号。
static inline uint32_t inl(uint16_t port)
{
    uint32_t ret;
    __asm__ volatile("in %0, %1" : "=a"(ret) : "Nd"(port));
    return ret;
}

// io_wait 是一个静态内联函数，用于在 I/O 操作中引入延迟。它通过调用 outb 函数向地址 0x80 发送一个字节，以确保 I/O 操作的同步。
static inline void io_wait(void)
{
    outb(0x80, 0);
}

#endif