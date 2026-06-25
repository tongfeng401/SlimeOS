#ifndef HEAP_P
#define HEAP_P

#include<type.h>
#include<pmm.h>

#define HEAP_START          0xC0000000
#define HEAP_INIT_SIZE      (4 * 1024)
#define HEAP_MAGIC_FREE     0xDEADBEEF
#define HEAP_MAGIC_ALLOC    0xFEEDFACE

typedef struct block_entry
{
    size_t size;
    uint32_t magic;
    struct block_entry* next;
}__attribute__((packed)) block_entry_t;

void heap_init();
void* kmalloc(size_t size);
void kmfree(void* ptr);

#endif