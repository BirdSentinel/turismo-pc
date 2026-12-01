/* Clears a pad's buttons and gives every button the default auto-repeat. */
#include "player_pad.h"

extern KeyRepeat g_gtmain_pad_repeat_timing;
void pad_buttons_clear(PadState *);

void player_pad_init_gtmain(PadState *pad)
{
    int i;

    pad_buttons_clear(pad);
    pad->rep = 0;
    for (i = 0; i < 16; i++) {
        pad->key_repeat[i] = g_gtmain_pad_repeat_timing;
    }
}
