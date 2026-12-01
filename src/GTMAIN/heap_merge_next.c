#include "heap.h"

void heap_merge_next(HeapBlk *blk)
{
    HeapBlk *next = blk->next;
    HeapBlk *nn;

    if (next != 0) {
        nn = next->next;
        if (nn != 0) {
            nn->prev = blk;
        }
        blk->next = nn;
        blk->size += next->size + 16;
    }
}
