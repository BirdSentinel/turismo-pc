#include "resource_name_index.h"

extern int g_gtmenu_img_arc_toc_ptr;
extern int g_gtmenu_img_arc_base_lba;
extern ResourceNameIndex g_gtmenu_img_name_index;
extern const char g_menu_img_arc[];
void * cd_load_archive_entry();

int menu_img_load(char *name)
{
    int index;

    index = find_resource_name(&g_gtmenu_img_name_index, name);
    return cd_load_archive_entry((int)g_menu_img_arc, g_gtmenu_img_arc_toc_ptr, g_gtmenu_img_arc_base_lba, index, 0, 0);
}
