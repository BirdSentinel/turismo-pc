#ifdef VERSION_EU
extern int g_gtmain_eu_key_repeat_delay;
extern int g_gtmain_eu_key_repeat_rate;
int menu_system_draw();
int menu_system_done();
int menu_system_update();
int kanji_cache_flush();
void menu_setup_ot_buffers();
void video_set_mode();
void video_set_vsync_interval();
void video_set_bg_color();
void load_font_page(int);
int crt_memset();
void race_menu_loop_setup_eu(int loop)
{
    menu_setup_ot_buffers();
    video_set_mode(0x21);
    *(char *)&g_gtmain_eu_key_repeat_delay = 0x1e;
    *(char *)&g_gtmain_eu_key_repeat_rate = 0xa;
    video_set_vsync_interval(1);
    video_set_bg_color(1, 0, 0, 0);
    load_font_page(5);
    crt_memset(loop, 0, 0x28);
    *(int *)(loop + 0x10) = (int)menu_system_draw;
    *(int *)(loop + 8) = (int)menu_system_update;
    *(int *)(loop + 0xc) = (int)menu_system_done;
    *(int *)(loop + 0x20) = (int)kanji_cache_flush;
}
#endif
