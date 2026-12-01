/* Indexes the HTML page names held in menu_raw.arc and locates its HTML page
   archive. */
#include "resource_name_index.h"

extern int g_gtmenu_html_arc_base;
extern ResourceNameIndex g_gtmenu_html_name_index;
extern int g_gtmenu_raw_arc_base;

void init_menu_resource_archive(void)
{
    int names_raw;
    int pages_raw;

    /* menu_raw.arc is a "@(#)GT-ARC": +0x10 and +0x4C hold the offsets of
       its entries 0 (the page names) and 5 (the page archive). */
    names_raw = g_gtmenu_raw_arc_base;
    build_resource_name_index(&g_gtmenu_html_name_index, (char *)(names_raw + *(int *)(names_raw + 0x10)));
    pages_raw = g_gtmenu_raw_arc_base;
    g_gtmenu_html_arc_base = pages_raw + *(int *)(pages_raw + 0x4c);
}
