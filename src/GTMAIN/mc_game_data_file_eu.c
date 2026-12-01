/* File parameters for saving or loading the game data on a memory card. */
#ifdef VERSION_EU
#include <string.h>
#include "mcfile.h"

extern int g_gtmain_eu_mc_vsync_cb;
extern char g_gtmain_eu_menu_work_area[];
extern struct mc_file g_gtmain_eu_mc_screen_state;
extern int g_gtmain_eu_mc_screen_draw_cb;

void mc_setup_game_data(int is_load, void (*vsync_func)(void), void (*draw_func)(int, int, int, int))
{
    struct mc_file *mc = &g_gtmain_eu_mc_screen_state;

    mc->buf = g_gtmain_eu_menu_work_area;
    mc->blocks = 5;
    mc->mode = 0;
    mc->is_load = is_load;
    mc->filename = "BESCES-00984GT";
    strcpy(mc->title,
           "\xa3\xc7\xa3\xd4\xa1\xa1\xa3\xe7\xa3\xe1\xa3\xed\xa3\xe5\xa1\xa1\xa3\xe4\xa3\xe1\xa3\xf4\xa3\xe1");
    g_gtmain_eu_mc_screen_draw_cb = (int)draw_func;
    g_gtmain_eu_mc_vsync_cb = (int)vsync_func;
}
#endif
