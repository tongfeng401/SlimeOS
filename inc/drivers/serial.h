#ifndef SERIAL_H
#define SERIAL_H

#include "kernel/stdint.h"
#include "arch/io.h"

#define COM1 0x3f8

void serial_init(); // serial_init 是一个用于初始化串行通信的函数。它通常在程序开始时调用，以设置串行端口的参数和准备数据传输。
void serial_put(uint8_t ch); // serial_put 函数用于通过串行接口发送一个字节（uint8_t 类型）数据。该函数通常用于串行通信中，将字符或数据发送到外部设备。
void serial_write(const uint8_t *word); // serial_write 是一个用于将字节数据写入串行接口的函数。它接受一个指向 uint8_t 类型的指针 word，该指针指向要发送的字节数据。

#endif