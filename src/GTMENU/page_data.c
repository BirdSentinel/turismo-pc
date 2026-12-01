/* Allocates a page node's data record. */
#include "page_node.h"

void *heap_alloc(unsigned int);

void *alloc_page_data(int size)
{
    return heap_alloc(size);
}
