#include "mcfile.h"

extern int g_gtmain_mc_done_callback;
extern char g_gtmain_mc_screen_state[];
extern int g_gtmain_mc_screen_draw_cb;
int menu_screen_noop();
int crt_strcpy();

void mc_set_file(int is_load, char *buf, char *filename, int mode, int blocks, char *title)
{
    struct mc_file *mc = (struct mc_file *)g_gtmain_mc_screen_state;

    mc->buf = buf;
    mc->mode = mode;
    mc->is_load = is_load;
    mc->filename = filename;
    mc->blocks = blocks;
    crt_strcpy(mc->title, title);
    g_gtmain_mc_screen_draw_cb = (int)menu_screen_noop;
    g_gtmain_mc_done_callback = 0;
}
