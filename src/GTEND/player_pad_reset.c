/* Clears a pad's buttons and gives every button the default auto-repeat. */

#include "player_pad.h"

extern KeyRepeat g_gtend_pad_repeat_cfg;
void pad_btn_clear();

void player_pad_reset(PadState *pad)
{
    int i;

    pad_btn_clear(pad);
    pad->rep = 0;
    for (i = 0; i < 16; i++) {
        pad->key_repeat[i] = g_gtend_pad_repeat_cfg;
    }
}
