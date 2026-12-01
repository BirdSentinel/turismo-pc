#include "resource_name_index.h"

int gtmenu_strcasecmp(char *, char *);

int find_resource_name(ResourceNameIndex *index, char *name)
{
    int i;

    for (i = 0; i < index->count; i++) {
        if (gtmenu_strcasecmp(name, index->lines[i]) == 0) {
            return i;
        }
    }
    return -1;
}
