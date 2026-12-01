/* Starts the C runtime heap: the region at base, cleared, becomes one free block. */
#include "heap.h"

extern HeapBlk *g_crt_heap_end;
extern unsigned int g_crt_heap_cur;
void *crt_memset(void *dst, int c, unsigned int n);

void heap_init_region(HeapBlk *base, unsigned int size)
{
    g_crt_heap_end = base;
    g_crt_heap_cur = size;
    if (size < 16) {
        size = 0;
    } else {
        size -= 16;
    }
    crt_memset(g_crt_heap_end, 0, g_crt_heap_cur);
    g_crt_heap_end->prev = 0;
    g_crt_heap_end->next = 0;
    g_crt_heap_end->size = size;
    g_crt_heap_end->flags &= ~1;
}
