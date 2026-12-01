/* Clears a pad's button words; with edge_mask 0 the next update reports no edges. */
#include "player_pad.h"

void pad_btn_clear(PadState *pad)
{
    pad->edge_mask = 0;
    pad->held = 0;
    pad->trig = 0;
    pad->rel = 0;
}
