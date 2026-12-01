/* Index of names in a newline-delimited menu resource list. */
#ifndef GTMENU_RESOURCE_NAME_INDEX_H
#define GTMENU_RESOURCE_NAME_INDEX_H

typedef struct ResourceNameIndex {
    int count;
    int unused; /* Four bytes; nothing reads them. */
    char *lines[1]; /* Backing storage extends this array. */
} ResourceNameIndex;

void build_resource_name_index(ResourceNameIndex *index, char *buf);
int find_resource_name(ResourceNameIndex *index, char *name);

#endif
