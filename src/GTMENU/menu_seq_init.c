#include "resource_name_index.h"

extern int g_gtmenu_seq_arc_base_ptr;
extern ResourceNameIndex g_gtmenu_seq_name_index;
extern int g_gtmenu_raw_arc_base;

void menu_seq_init(void)
{
    int v1;
    int v2;

    v1 = g_gtmenu_raw_arc_base;
    build_resource_name_index(&g_gtmenu_seq_name_index, (char *)(v1 + *(int *)(v1 + 0x28)));
    v2 = g_gtmenu_raw_arc_base;
    g_gtmenu_seq_arc_base_ptr = v2 + *(int *)(v2 + 0x34);
}
