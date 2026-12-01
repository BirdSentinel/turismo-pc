extern int g_gtmenu_carwash_active_flag;
extern int g_gtmenu_carwash_prev_handler;
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
void bgm_change(int);
void bgm_start();
void bgm_stop();
void load_menu_page(char *);

const char g_map_htm[] = "MAP.HTM";

void carwash_close(void)
{
    int v1;
    unsigned short v2;

    v1 = g_gtmenu_carwash_prev_handler;
    *(char *)&g_gtmenu_carwash_active_flag = 0;
    g_gtmenu_active_event_handler = v1;
    bgm_stop();
    bgm_change(1);
    bgm_start();
    v2 = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 1;
    g_gtmenu_prev_page_id = v2;
    load_menu_page((char *)g_map_htm);
}
