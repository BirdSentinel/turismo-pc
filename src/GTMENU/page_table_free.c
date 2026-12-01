/* Frees a table's cells and every node in them; the table record is its caller's. */
#include "page_node.h"

void free_page_node(PageNode *node);
void heap_free(void *);

void free_page_table(PageTable *table)
{
    PageCell *cell = table->head;

    while (cell != 0) {
        PageNode *node = cell->head;
        PageCell *next = cell->next;
        while (node != 0) {
            PageNode *cur = node;
            node = node->next;
            free_page_node(cur);
        }
        heap_free(cell);
        cell = next;
    }
}
