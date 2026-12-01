/* The size of the C runtime heap's largest free block, 0 when no block is free. */
#include "heap.h"

extern HeapBlk *g_crt_heap_end;

unsigned int heap_max_free_block(void)
{
    HeapBlk *blk = g_crt_heap_end;
    unsigned int best = 16;

    while (blk != 0) {
        if ((blk->flags & 1) == 0 && best < blk->size) {
            best = blk->size;
        }
        blk = blk->next;
    }
    return best - 16;
}
