/* Clears a pad's buttons and gives every button the default auto-repeat. */
#include "player_pad.h"

extern KeyRepeat g_gtos_key_repeat_default;
void pad_btn_clear(PadState *);

void player_pad_init(PadState *pad)
{
    int i;

    pad_btn_clear(pad);
    pad->rep = 0;
    for (i = 0; i < 16; i++) {
        pad->key_repeat[i] = g_gtos_key_repeat_default;
    }
}
