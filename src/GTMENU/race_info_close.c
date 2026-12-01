int g_gtmenu_race_info_page_id = 0;
extern int g_gtmenu_race_info_prev_handler;
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
int page_id_to_name();
int load_menu_page();

int race_info_close(void)
{
    unsigned short v1;
    unsigned short v2;
    int v3;
    int v4;

    v1 = *(unsigned short *)&g_gtmenu_race_info_page_id;
    v2 = *(unsigned short *)&g_gtmenu_cur_page_id;
    v3 = g_gtmenu_race_info_prev_handler;
    *(short *)&g_gtmenu_prev_page_id = v2;
    *(short *)&g_gtmenu_cur_page_id = v1;
    g_gtmenu_active_event_handler = v3;
    v4 = page_id_to_name(v1 << 0x10 >> 0x10);
    return load_menu_page(v4);
}
