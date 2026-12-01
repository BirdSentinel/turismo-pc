#include "page_node.h"

extern char g_gtmenu_page_parse_flags[];
void crt_memset(void *, int, int);

void begin_page_table(short border, short cellpad, short cellspace, short value)
{
    PageNode *node;
    unsigned int *flags;

    node = new_page_node();
    node->data.table = alloc_page_data(PAGE_TABLE_BYTES);
    crt_memset(node->data.raw, 0, PAGE_TABLE_BYTES);
    node->data.table->type = PAGE_NODE_TABLE;
    node->data.table->flags = 0;
    flags = (unsigned int *)g_gtmenu_page_parse_flags;
    __asm__("" : "=r"(flags) : "0"(flags) : "memory");
    if ((*flags & 0x800) != 0) {
        node->data.table->flags |= 0x800;
        *flags &= ~0x800U;
    }
    node->data.table->border = border;
    node->data.table->cellpad = cellpad;
    node->data.table->cellspace = cellspace;
    node->data.table->attr_width = value;
    node->next = 0;
    __asm__("" : : : "memory");
    g_gtmenu_page_active_table_node = node;
}
