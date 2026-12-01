#include "page_node.h"

char *crt_strcpy(char *, const char *);
int image_ext_flags(char *);
int append_page_node(int, int);

void append_page_image(int list, int align, char *name, char *tag)
{
    PageNode *node;

    node = new_page_node();
    node->data.image = alloc_page_data(sizeof(PageImage));
    node->data.image->type = PAGE_NODE_IMAGE;
    crt_strcpy(node->data.image->name, name);
    crt_strcpy(node->data.image->tag, tag);
    node->data.image->flags = image_ext_flags(name) | align;
    node->data.image->size.word = 0;
    node->next = 0;
    append_page_node(list, (int)node);
}
