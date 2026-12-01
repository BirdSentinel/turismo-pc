#include "resource_name_index.h"

extern int g_gtmenu_html_arc_base;
extern ResourceNameIndex g_gtmenu_html_name_index;
extern char g_gtmenu_html_decomp_buf[];
extern int g_gtmenu_last_html_arc_idx;
int decompress_archive_entry();

int load_menu_resource_by_name(int res_name)
{
    int v = find_resource_name(&g_gtmenu_html_name_index, (char *)res_name);

    g_gtmenu_last_html_arc_idx = v;
    return decompress_archive_entry(g_gtmenu_html_arc_base, v, g_gtmenu_html_decomp_buf, 0);
}
