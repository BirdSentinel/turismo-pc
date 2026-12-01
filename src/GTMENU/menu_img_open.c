#include "archive.h"
#include "resource_name_index.h"

extern int g_gtmenu_img_arc_toc_ptr;
extern int g_gtmenu_img_arc_base_lba;
extern ResourceNameIndex g_gtmenu_img_name_index;
extern int g_gtmenu_raw_arc_base;
int cd_open_archive_header();

extern int g_gtmenu_img_arc_header;
const char g_menu_img_arc[] = "menu_img.arc";

void menu_img_open(
#if defined(VERSION_US) || defined(VERSION_EU)
    int index
#else
    void
#endif
)
{
    int v1;
#if defined(VERSION_US) || defined(VERSION_EU)
    ArchiveHeader *arc;
    char *base;
    int lba;
    int loaded;

    arc = (ArchiveHeader *)cd_open_archive_header((int)g_menu_img_arc, (int)&lba, 0, 0);
    g_gtmenu_img_arc_header = (int)arc;
    g_gtmenu_img_arc_base_lba = (arc->entries[index].offset >> 11) + lba;
    loaded = cd_open_archive_header(0, (int)&g_gtmenu_img_arc_base_lba, 0, 0);
    base = (char *)g_gtmenu_raw_arc_base;
    v1 = *(int *)(base + 0x1c);
    g_gtmenu_img_arc_toc_ptr = loaded;
    build_resource_name_index(&g_gtmenu_img_name_index, base + v1);
#else
    v1 = g_gtmenu_raw_arc_base;
    build_resource_name_index(&g_gtmenu_img_name_index, (char *)(v1 + *(int *)(v1 + 0x1c)));
    g_gtmenu_img_arc_toc_ptr = cd_open_archive_header((int)g_menu_img_arc, (int)&g_gtmenu_img_arc_base_lba, 0, 0);
#endif
}
