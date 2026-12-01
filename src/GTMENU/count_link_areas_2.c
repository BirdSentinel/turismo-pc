/* Counts the link areas of every link area group. */
#include "link_area.h"

extern struct LinkAreaGroup *g_gtmenu_link_group_list;

static int count_link_areas_gtmenu(void)
{
    struct LinkAreaGroup *group;
    struct LinkArea *area;
    int count;

    count = 0;
    for (group = g_gtmenu_link_group_list; group != 0; group = group->next) {
        for (area = group->head; area != 0; area = area->next) {
            ++count;
        }
    }
    return count;
}
