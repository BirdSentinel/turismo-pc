#ifdef VERSION_US
#define RACE_MENU_FONT_INIT load_font_page
#else
#define RACE_MENU_FONT_INIT font_init_alias
#endif
#ifndef VERSION_EU
#include "player_pad.h"
extern KeyRepeat g_gtmain_pad_repeat_timing;
void menu_system_draw(void);
int menu_system_done(void);
int menu_system_update(void);
void kanji_cache_flush(void);
void menu_setup_ot_buffers(void);
void video_set_mode(int);
void video_set_vsync_interval(int);
void video_set_bg_color(unsigned char, unsigned char, unsigned char, unsigned char);
void RACE_MENU_FONT_INIT();
int crt_memset();
void race_menu_loop_setup(int loop)
{
    menu_setup_ot_buffers();
    video_set_mode(1);
    g_gtmain_pad_repeat_timing.delay = 30;
    g_gtmain_pad_repeat_timing.repeat = 10;
    video_set_vsync_interval(1);
    video_set_bg_color(1, 0, 0, 0);
    RACE_MENU_FONT_INIT(5);
    crt_memset(loop, 0, 0x28);
    *(int *)(loop + 0x10) = (int)menu_system_draw;
    *(int *)(loop + 8) = (int)menu_system_update;
    *(int *)(loop + 0xc) = (int)menu_system_done;
    *(int *)(loop + 0x20) = (int)kanji_cache_flush;
}
#endif
