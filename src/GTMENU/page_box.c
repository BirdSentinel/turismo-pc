#include "page_node.h"

int append_page_node(int, int);

void append_page_box(int list, int flags, int h, int w)
{
    PageNode *node;
    PageBox *box;

    node = new_page_node();
    box = alloc_page_data(sizeof(PageBox));
    node->data.box = box;
    box->type = PAGE_NODE_BOX;
    node->data.box->flags = flags;
    node->data.box->w = w;
    node->data.box->h = h;
    node->next = 0;
    append_page_node(list, (int)node);
}
