#include "heap.h"

extern void *heap_alloc(unsigned int size);
extern void *crt_memcpy(void *dst, const void *src, unsigned int n);
extern void heap_merge_next(HeapBlk *blk);
extern void heap_split_block(HeapBlk *blk, unsigned int size);

void *gtmenu_realloc(void *ptr, unsigned int size)
{
    HeapBlk *blk;
    unsigned int old_size;
    unsigned int aligned;
    HeapBlk *next;

    if (ptr == 0)
        return heap_alloc(size);

    aligned = size + 15;
    aligned &= ~15U;
    blk = (HeapBlk *)ptr - 1;
    old_size = blk->size;
    if (old_size != aligned) {
        if (aligned >= old_size) {
            next = blk->next;
            if (next == 0 || (next->flags & 1) || old_size + next->size + sizeof(*blk) < aligned) {
                ptr = heap_alloc(aligned);
                if (ptr == 0)
                    return 0;
                crt_memcpy(ptr, blk + 1, old_size);
                return ptr;
            }
            heap_merge_next(blk);
        }
        heap_split_block(blk, aligned);
    }
    return ptr;
}
