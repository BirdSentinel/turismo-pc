#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "memory_card_state.h"

extern char mc_setting_title[];
extern int g_gtos_mc_busy_vsync_cb;
extern char g_gtos_mc_save_area[];
extern char g_gtos_mc_op_ctx[];
extern int g_gtos_mc_draw_cb;
int menu_screen_noop();
int crt_strcpy();

void mc_setup_setting(void (*vsync_func)(void), int is_load)
{
    struct MemoryCardState *card = (struct MemoryCardState *)g_gtos_mc_op_ctx;

    g_gtos_mc_busy_vsync_cb = (int)vsync_func;
    card->buf = g_gtos_mc_save_area;
    card->blocks = 2;
    card->mode = 2;
    card->is_load = is_load;
    card->filename = "BISCPS-10045CS";
    crt_strcpy(card->title, mc_setting_title);
    g_gtos_mc_draw_cb = (int)menu_screen_noop;
}
#endif
