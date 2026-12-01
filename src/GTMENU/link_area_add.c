#include "link_area.h"

extern int g_gtmenu_link_group_tail;
void link_area_append_node(int, int);
void *heap_alloc(unsigned int);
char *crt_strcpy(char *, const char *);

void append_link_area(char *href, int shape, const LinkAreaCoords *coords)
{
    struct LinkArea *area;

    area = heap_alloc(sizeof(struct LinkArea));
    area->next = 0;
    crt_strcpy(area->href, href);
    area->shape = shape;
    area->coords = *coords;
    link_area_append_node(g_gtmenu_link_group_tail, (int)area);
}
