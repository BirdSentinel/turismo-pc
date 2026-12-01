/* Links a cell to the end of the current table's cell list. */
#include "page_node.h"

void append_page_cell(PageCell *cell)
{
    if (g_gtmenu_page_active_table_node->data.table->tail != 0) {
        g_gtmenu_page_active_table_node->data.table->tail->next = cell;
        __asm__ volatile("" ::: "memory");
        g_gtmenu_page_active_table_node->data.table->tail = cell;
    } else {
        PageTable *table;
        __asm__ volatile("" ::: "memory");
        table = g_gtmenu_page_active_table_node->data.table;
        table->tail = cell;
        table->head = cell;
    }
}
