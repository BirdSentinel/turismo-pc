extern int g_gtmenu_vs_prev_handler;
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
int vs_screen_free();
void scroll_list_set_active_gtmenu();
int load_menu_page();
void set_pad2_enabled();

int vs_screen_close(void)
{
    vs_screen_free();
    scroll_list_set_active_gtmenu(0);
    set_pad2_enabled(0);
    g_gtmenu_active_event_handler = g_gtmenu_vs_prev_handler;
    g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 12;
    return load_menu_page("GTF.HTM");
}
