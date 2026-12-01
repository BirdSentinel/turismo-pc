#include "heap.h"

void heap_split_block(HeapBlk *blk, unsigned int size)
{
    HeapBlk *next;
    HeapBlk *old_next;

    if (blk->size < size + 32) {
        return;
    }
    next = (HeapBlk *)((unsigned int)blk + size + 16);
    *next = *blk;
    old_next = blk->next;
    blk->next = next;
    next->prev = blk;
    blk->size = size;
    next->size -= 16;
    next->size -= size;
    next->flags &= ~1;
    if (old_next != 0) {
        old_next->prev = next;
    }
}
