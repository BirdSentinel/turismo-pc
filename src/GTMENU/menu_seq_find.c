#include "resource_name_index.h"

extern int g_gtmenu_seq_arc_base_ptr;
extern ResourceNameIndex g_gtmenu_seq_name_index;

int menu_seq_find(char *name)
{
    int index;
    int arc;

    index = find_resource_name(&g_gtmenu_seq_name_index, name);
    arc = g_gtmenu_seq_arc_base_ptr;
    return arc + *(int *)(arc + ((index << 1) + index << 2) + 0x10);
}
