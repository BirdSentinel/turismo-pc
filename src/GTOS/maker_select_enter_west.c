/* Maker select screen, Western builds: enter handler; the maker menu gets one
   item per bonus maker the arcade has unlocked. */
#include "arcade_bonus.h"
#include "scroll_menu.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern struct ScrollMenuItem g_gtos_maker_menu_item_01_us;
extern struct ScrollMenu g_gtos_maker_scroll_menu_us;
extern unsigned char g_gtos_us_selected_language;
void arcade_midi_start();
void arcade_xa_stop();
void scroll_menu_reset_gtos();

int maker_select_enter(void)
{
    arcade_xa_stop();
    if (g_gtos_us_selected_language == 0) {
        g_gtos_maker_menu_item_01_us.flags = 8;
    }
    g_gtos_maker_scroll_menu_us.count = arcade_bonus_maker_count() + 6;
    arcade_midi_start(1);
    scroll_menu_reset_gtos(&g_gtos_maker_scroll_menu_us);
    return 0;
}
#endif
