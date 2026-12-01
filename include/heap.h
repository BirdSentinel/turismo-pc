#ifndef HEAP_H
#define HEAP_H

/* A block of the C runtime heap: this header, on a list in address order,
   followed by size bytes of storage. Bit 0 of flags marks the block in use. */
typedef struct HeapBlk {
    struct HeapBlk *prev;
    struct HeapBlk *next;
    unsigned int size;
    unsigned int flags;
} HeapBlk;

#endif
