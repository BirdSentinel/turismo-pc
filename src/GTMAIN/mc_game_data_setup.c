/* File parameters for saving or loading the game data on a memory card. */
#include "mcfile.h"

#if defined(VERSION_US) || defined(VERSION_EU)
char mc_game_data_title[20] = {
    0xa3, 0xc7, 0xa3, 0xd4, 0xa5, 0xb2, 0xa1, 0xbc, 0xa5, 0xe0, 0xa5, 0xc7, 0xa1, 0xbc, 0xa5, 0xbf,
    0x00, 0x00, 0x00, 0x00,
};
#else
#include "gtmain_memcard_data_jp.h"
#endif
extern int g_gtmain_mc_done_callback;
extern char g_gtmain_menu_work_area[];
extern char g_gtmain_mc_screen_state[];
extern int g_gtmain_mc_screen_draw_cb;
int crt_strcpy();

static void mc_prepare_game_data_jp(int is_load, void (*vsync_func)(void), void (*draw_func)(int, int, int, int))
{
    struct mc_file *mc = (struct mc_file *)g_gtmain_mc_screen_state;

    mc->buf = g_gtmain_menu_work_area;
    mc->blocks = 5;
    mc->is_load = is_load;
    mc->mode = 0;
    mc->filename = "BISCPS-10045GT";
    crt_strcpy(mc->title, mc_game_data_title);
    g_gtmain_mc_screen_draw_cb = (int)draw_func;
    g_gtmain_mc_done_callback = (int)vsync_func;
}
