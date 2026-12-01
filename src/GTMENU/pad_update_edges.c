/* Stores a pad's buttons and the edges since the last frame (trig down, rel up), limited to edge_mask,
   which then reopens to every button. */
#include "player_pad.h"

void pad_update_edges(PadState *pad, unsigned short buttons)
{
    unsigned short mask = pad->edge_mask;
    unsigned short prev = pad->held;
    unsigned short diff;

    pad->edge_mask = 0xffff;
    pad->held = buttons;
    diff = prev ^ buttons;
    pad->trig = mask & (diff & buttons);
    pad->rel = mask & (diff & prev);
}
