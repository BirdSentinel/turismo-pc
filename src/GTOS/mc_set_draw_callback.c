/* Sets the card operation's draw callback. No routine calls it. */
#include "memory_card_state.h"

extern char g_gtos_mc_save_area[];

static void mc_set_draw_callback_gtos(int draw_func)
{
    /* The card operation state follows the save data area. */
    struct MemoryCardState *card = (struct MemoryCardState *)(g_gtos_mc_save_area + 0x1f000);

    card->draw_func = draw_func;
}
