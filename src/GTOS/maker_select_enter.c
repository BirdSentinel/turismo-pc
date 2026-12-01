#include "arcade_bonus.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_gtos_maker_scroll_menu_jp[];
void arcade_midi_start();
void arcade_xa_stop();
void scroll_menu_reset_gtos();

int maker_select_enter(void)
{
    int v1;
    int v2;

    arcade_xa_stop();
    v1 = arcade_bonus_maker_count();
    v2 = (int)(char *)&g_gtos_maker_scroll_menu_jp;
    *(char *)v2 = (char)(v1 + 6);
    arcade_midi_start(1);
    scroll_menu_reset_gtos(v2);
    return 0;
}
#endif
