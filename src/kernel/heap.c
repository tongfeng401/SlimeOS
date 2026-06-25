#include<heap.h>

static block_entry_t* free_heap = NULL;
static size_t heap_end = HEAP_START;

void heap_init()
{
    uint32_t phy_addr = pmm_alloc_page();
    if (phy_addr == (uint32_t)-1)
    {
        return;
    }

    map_page(HEAP_START, phy_addr, 2);
     
    free_heap = (block_entry_t*)HEAP_START;
    free_heap->size = HEAP_INIT_SIZE;
    free_heap->magic = HEAP_MAGIC_FREE;
    free_heap->next = NULL;
    heap_end = HEAP_START + HEAP_INIT_SIZE;
}

static void merge_freeblock()
{
    block_entry_t* cur = free_heap;
    while (cur && cur->next)
    {
        if ((uint32_t)cur + cur->size == (uint32_t)cur->next && cur->next->magic == HEAP_MAGIC_FREE)
        {
            cur->size = cur->size + cur->next->size;
            cur->next = cur->next->next;
        }
        else
        {
            cur = cur->next;
        }
        
    }
    
}

void* kmalloc(size_t size)
{
    block_entry_t* cur = free_heap;
    block_entry_t* pre = NULL;
    
    size = (size + 7) & ~7;
    size_t total = size + sizeof(block_entry_t);
    
    if (!(size))
    {
        return NULL;
    }
    
    while (cur)
    {
        if (cur->magic == HEAP_MAGIC_FREE)
        {
            if (cur->size >= total + sizeof(block_entry_t) + 8)
            {
                block_entry_t* new_block = (block_entry_t*)((uint32_t)cur + total);
                new_block->size = cur->size - size - sizeof(block_entry_t);
                new_block->magic = HEAP_MAGIC_FREE;
                new_block->next = cur->next;
                cur->size = size + sizeof(block_entry_t);
                cur->next = new_block;
            }
            else
            {
                if (pre) pre->next = cur->next;
                else free_heap = cur->next;
            }
            cur->magic = HEAP_MAGIC_ALLOC;
            return (void*)((uint32_t)(cur) + sizeof(block_entry_t));
        }
        
        pre = cur;
        cur = pre->next;
    }
    return NULL;
}

void kmfree(void* ptr)
{
    if (!(ptr)) return;
    block_entry_t* block = (block_entry_t*)((uint32_t)(ptr) - sizeof(block_entry_t));
    if (block->magic != HEAP_MAGIC_ALLOC) return;
    if (block->magic == HEAP_MAGIC_FREE) return;
    block->magic = HEAP_MAGIC_FREE;
    block->next = free_heap;
    free_heap = block;
    merge_freeblock();
}

