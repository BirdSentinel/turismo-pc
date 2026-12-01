#include "player_pad.h"
extern KeyRepeat g_gtos_key_repeat_default;
extern int g_gtos_key_repeat_interval;
void menu_draw_frame(void);
int menu_is_exiting();
int menu_update_frame();
void kanji_cache_flush(void);
void menu_setup_ot_buffers();
void disp_init_mode();
void disp_set_vsync();
void disp_set_bg_color();
void font_init_alias();
int crt_memset();

void menu_init(int loop)
{
    menu_setup_ot_buffers();
    disp_init_mode(1);
    g_gtos_key_repeat_default.delay = 0x1e;
    *(char *)&g_gtos_key_repeat_interval = 0xa;
    disp_set_vsync(1);
    disp_set_bg_color(1, 0, 0, 0);
    font_init_alias(5);
    crt_memset(loop, 0, 0x28);
    *(int *)(loop + 0x10) = (int)menu_draw_frame;
    *(int *)(loop + 8) = (int)menu_update_frame;
    *(int *)(loop + 0xc) = (int)menu_is_exiting;
    *(int *)(loop + 0x20) = (int)kanji_cache_flush;
}
