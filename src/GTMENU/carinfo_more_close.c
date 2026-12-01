extern int g_gtmenu_carinfo_more_return_page;
extern int g_gtmenu_jp_carinfo_prev_handler;
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
int page_open_carinfo();
void car_preview_set_pitch_gtmenu();

int carinfo_more_close(void)
{
    unsigned short v1;

    g_gtmenu_active_event_handler = g_gtmenu_jp_carinfo_prev_handler;
    car_preview_set_pitch_gtmenu(-96);
    v1 = *(unsigned short *)&g_gtmenu_carinfo_more_return_page;
    *(short *)&g_gtmenu_prev_page_id = *(unsigned short *)&g_gtmenu_cur_page_id;
    *(short *)&g_gtmenu_cur_page_id = v1;
    return page_open_carinfo(v1 << 0x10 >> 0x10);
}
