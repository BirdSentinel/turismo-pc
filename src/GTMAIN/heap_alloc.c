#include "heap.h"

extern HeapBlk *g_crt_heap_end;
void heap_split_block(HeapBlk *blk, unsigned int size);

void *heap_alloc(unsigned int size)
{
    unsigned int aligned;
    HeapBlk *blk;
    HeapBlk *best;

    aligned = (size + 15) & ~15;
    blk = g_crt_heap_end;
    best = 0;
    while (blk != 0) {
        if (!(blk->flags & 1) && blk->size >= aligned) {
            if (best == 0 || blk->size < best->size) {
                best = blk;
            }
        }
        blk = blk->next;
    }
    if (best == 0) {
        return 0;
    }
    heap_split_block(best, aligned);
    best->flags |= 1;
    return best + 1;
}
