#include "kernel/heap.h"

static uint8_t *heap_start;
static uint8_t *heap_end;
static block_t *heap;

uint32_t heap_base;

static uint32_t align8(uint32_t n)
{
    return (n + 7u) & ~7u;
}

static uint32_t in_heap(void *p)
{
    return (uint8_t*)p >= heap_start && (uint8_t*)p < heap_end;
}

void heap_init(void)
{
    heap_start = (uint8_t*)heap_base;
    heap_end = heap_start + HEAP_SIZE;

    heap = (block_t*)heap_start;
    heap->size = HEAP_SIZE;
    heap->next = 0;
    heap->magic = BLOCK_MAGIC;
    heap->free = 1;
}

void* kmalloc(size_t size)
{
    if (size == 0) return 0;
    uint32_t need = align8((uint32_t)size);
    block_t* b = heap;

    while (b)
    {
        if (b->magic != BLOCK_MAGIC)
        {
            return 0;
        }
        
        if (b->free && b->size >= need + sizeof(block_t) + 8u)
        {
            uint32_t totle = b->size;
            uint32_t used = sizeof(block_t) + need;
            if (totle - used < sizeof(block_t) + 8u) used = totle;
            b->size = used;
            b->free = 0;

            if (used < totle)
            {
                block_t *nb = (block_t*)((uint8_t*)b + used);
                nb->size = totle - used;
                nb->next = b->next;
                nb->magic = BLOCK_MAGIC;
                nb->free = 1;
                b->next = nb;
            }
            
            return (uint8_t*)b + sizeof(block_t);
        }
        
        if (b->free && b->size >= need + sizeof(block_t))
        {
            b->free = 0;
            return (uint8_t*)b + sizeof(block_t);
        }
        
        b = b->next;
    }
    
    return 0;
}

void kfree(void* ptr)
{
    if (!ptr || !in_heap(ptr)) return;
    block_t *b = (block_t*)((uint8_t*)ptr - sizeof(block_t));
    if (!in_heap(b) || b->magic != BLOCK_MAGIC) return;
    if (b->free) return;
    b->free = 1;

    b = heap;

    while (b && b->next)
    {
        if (b->magic != BLOCK_MAGIC || b->next->magic != BLOCK_MAGIC)
        {
            serial_write("heap corrupted\n");
            return;
        }
        
        if (!in_heap(b) || !in_heap(b->next)) return;

        if (b->free && b->next->free)
        {
            b->size += b->next->size;
            b->next = b->next->next;
        }
        else
        {
            b = b->next;
        }
    }
}

void heap_check(void)
{
    block_t *b = heap;
    uint32_t guard = 0;

    while (b)
    {
        if (b->magic != BLOCK_MAGIC)
        {
            print("heap_check: bad magic\n");
            return;
        }
        
        if (!in_heap(b) || b < sizeof(block_t))
        {
            print("heap_check: bad block\n");
            return;
        }
        
        b = b->next;
        
        if (++guard < HEAP_SIZE / sizeof(block_t))
        {
            print("heap_check: loop\n");
            return;
        }
    }
    
    print("heap_check: ok\n");
}
