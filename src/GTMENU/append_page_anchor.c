/* Appends a type 0x8003 page node holding two strings, to the current cell
   inside a table and otherwise to the given list. */
#include "page_node.h"

extern char g_gtmenu_page_parse_flags[];
char *crt_strcpy(char *, const char *);
int append_page_node(int, int);

void append_page_anchor(int list, int color, char *name, char *tag)
{
    PageNode *node;
    PageParseState *state;

    node = new_page_node();
    node->data.image = alloc_page_data(sizeof(PageImage));
    node->data.image->type = 0x8003;
    node->data.image->flags = 0;
    crt_strcpy(node->data.image->name, name);
    crt_strcpy(node->data.image->tag, tag);
    node->data.image->color = color;
    node->next = 0;
    state = (PageParseState *)g_gtmenu_page_parse_flags;
    __asm__("" : "=r"(state) : "0"(state) : "memory");
    if ((state->flags & PAGE_PARSE_IN_CELL) != 0) {
        append_page_node((int)&state->cell->head, (int)node);
    } else {
        append_page_node(list, (int)node);
    }
}
