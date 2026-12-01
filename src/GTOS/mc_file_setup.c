/* File parameters for a memory-card save or load. */
#include "memory_card_state.h"

extern int g_gtos_mc_busy_vsync_cb;
extern char g_gtos_mc_op_ctx[];
extern int g_gtos_mc_draw_cb;
int menu_screen_noop(void);
int crt_strcpy();

static void mc_setup_file(int is_load, char *buf, const char *filename, int mode,
                   int blocks, const char *title)
{
    struct MemoryCardState *card = (struct MemoryCardState *)g_gtos_mc_op_ctx;

    card->buf = buf;
    card->mode = mode;
    card->is_load = is_load;
    card->filename = filename;
    card->blocks = blocks;
    crt_strcpy(card->title, title);
    g_gtos_mc_draw_cb = (int)menu_screen_noop;
    g_gtos_mc_busy_vsync_cb = 0;
}
