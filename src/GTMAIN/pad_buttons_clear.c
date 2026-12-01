/* Clears a pad's edge mask and button words. */
#include "player_pad.h"

void pad_buttons_clear(PadState *pad)
{
    pad->edge_mask = 0;
    pad->held = 0;
    pad->trig = 0;
    pad->rel = 0;
}
