/* Clears a pad's buttons and gives every button the default auto-repeat. */
#include "player_pad.h"

extern KeyRepeat g_gtmenu_key_repeat_default;
void pad_clear_edges(PadState *);

void reset_pad_state(PadState *pad)
{
    int i;

    pad_clear_edges(pad);
    pad->rep = 0;
    for (i = 0; i < 16; i++) {
        pad->key_repeat[i] = g_gtmenu_key_repeat_default;
    }
}
