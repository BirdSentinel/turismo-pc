/* Forgets a pad's buttons, so its next update reports no edges. */
#include "player_pad.h"

void pad_clear_edges(PadState *pad)
{
    pad->edge_mask = 0;
    pad->held = 0;
    pad->trig = 0;
    pad->rel = 0;
}
