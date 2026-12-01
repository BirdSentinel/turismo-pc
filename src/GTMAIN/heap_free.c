#include "heap.h"

void heap_merge_next(HeapBlk *blk);

void heap_free(void *ptr)
{
    HeapBlk *blk = (HeapBlk *)ptr - 1;
    HeapBlk *p;

    blk->flags &= ~1;
    p = blk->prev;
    for (;;) {
        if (p == 0 || (p->flags & 1)) {
            break;
        }
        blk = p;
        p = p->prev;
    }
    while ((p = blk->next) != 0 && !(p->flags & 1)) {
        heap_merge_next(blk);
    }
}
