/* Pad: latches a frame's buttons and the edges since the last. */
#include "player_pad.h"

void pad_buttons_update(PadState *pad, unsigned short buttons)
{
    unsigned short edge_mask = pad->edge_mask;
    unsigned short prev = pad->held;
    unsigned short diff;

    pad->edge_mask = 0xffff;
    pad->held = buttons;
    diff = prev ^ buttons;
    pad->trig = edge_mask & (diff & buttons);
    pad->rel = edge_mask & (diff & prev);
}
