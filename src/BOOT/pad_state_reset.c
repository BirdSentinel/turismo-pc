/* Clears a pad's buttons and gives every button the default auto-repeat. */
#include "player_pad.h"

KeyRepeat g_boot_key_repeat_default = { 30, 10, 0 };
void pad_buttons_clear();

void pad_state_reset(PadState *pad)
{
    int i;

    pad_buttons_clear(pad);
    pad->rep = 0;
    for (i = 0; i < 16; i++) {
        pad->key_repeat[i] = g_boot_key_repeat_default;
    }
}
