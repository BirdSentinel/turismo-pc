/* Allocates a zeroed table cell with an empty node list. */
#include "page_node.h"

void *heap_alloc(unsigned int);
void crt_memset(void *, int, int);

PageCell *new_page_cell(void)
{
    PageCell *cell = heap_alloc(sizeof(PageCell));

    crt_memset(cell, 0, sizeof(PageCell));
    cell->tail = 0;
    cell->head = 0;
    return cell;
}
