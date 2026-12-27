#ifndef HEAP_H
#define HEAP_H

#include "kernel/stdint.h"
#include "kernel/stdio.h"

#define HEAP_SIZE (4u * 1024u * 1024u)
#define BLOCK_MAGIC 0x51A7E0C5u

extern uint32_t heap_base;

typedef struct heap
{
    uint32_t size;
    struct heap *next;
    uint32_t magic;
    uint32_t free;
}__attribute__((packed)) block_t;


void heap_init(void);
void* kmalloc(size_t size);
void kfree(void* ptr);
void heap_check(void);

#endif