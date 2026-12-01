/* Appends a link area to a link area group's list. */
#include "link_area.h"

void link_area_append_node(int group_addr, int area_addr)
{
    struct LinkAreaGroup *group = (struct LinkAreaGroup *)group_addr;
    struct LinkArea *area = (struct LinkArea *)area_addr;
    struct LinkArea *tail;

    tail = group->tail;
    if (tail != 0) {
        tail->next = area;
        group->tail = area;
    } else {
        group->tail = area;
        group->head = area;
    }
}
