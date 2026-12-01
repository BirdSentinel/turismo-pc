extern int g_gtmenu_scroll_list_primary;
extern int g_gtmenu_scroll_list_secondary;

int scroll_list_get_slot(int use_secondary)
{
    int v1;

    if (use_secondary != 0) {
        v1 = g_gtmenu_scroll_list_secondary;
    } else {
        v1 = g_gtmenu_scroll_list_primary;
    }
    return v1;
}
