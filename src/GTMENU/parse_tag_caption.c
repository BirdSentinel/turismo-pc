/* Parses a page's <CAPTION> tag: opening it marks the table and sends the text that follows
 * to the table's caption, closing it ends that. */
#include "page_table.h"
#include "page_node.h"

extern PageParseState g_gtmenu_page_parse_flags;

char *parse_tag_caption(void *list, char *src)
{
    int table_flags;
    int align;
    PageTable *table;

    table_flags = 0;
    if ((*src++ & 0x80) != 0) {
        g_gtmenu_page_parse_flags.flags &= ~PAGE_PARSE_IN_CAPTION;
    } else {
        align = *src++;
        if (align == 6) {
            table_flags = 0x20;
        }
        table = g_gtmenu_page_active_table_node->data.table;
        table->flags = table_flags | table->flags;
        g_gtmenu_page_parse_flags.flags |= PAGE_PARSE_IN_CAPTION;
    }
    return src;
}
