/* Appends a node to a page node list: the list's first word is its head, its second its tail. */
#include "page_node.h"

int append_page_node(int list, int node)
{
    PageNode **ends = (PageNode **)list;
    PageNode *tail;

    tail = ends[1];
    if (tail != 0) {
        tail->next = (PageNode *)node;
        ends[1] = (PageNode *)node;
    } else {
        ends[1] = (PageNode *)node;
        ends[0] = (PageNode *)node;
    }
    return (int)tail;
}
