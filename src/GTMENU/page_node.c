/* Allocates a zeroed page node. */
#include "page_node.h"

void *heap_alloc(unsigned int);
void crt_memset(void *, int, int);

PageNode *new_page_node(void)
{
    PageNode *node;

    node = heap_alloc(sizeof(PageNode));
    crt_memset(node, 0, sizeof(PageNode));
    return node;
}
