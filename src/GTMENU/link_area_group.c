/* Adds a named, empty link area group to the page's group list. */
#include "link_area.h"

void *heap_alloc(unsigned int);
char *crt_strcpy(char *, const char *);
void append_link_area_group(struct LinkAreaGroup *);

void add_link_area_group(char *name)
{
    struct LinkAreaGroup *group = heap_alloc(sizeof(struct LinkAreaGroup));

    crt_strcpy(group->name, name);
    group->next = 0;
    group->head = 0;
    group->tail = 0;
    group->origin = 0;
    append_link_area_group(group);
}
