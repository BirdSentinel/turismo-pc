/* Player pad: disconnects a pad and clears its buttons, controls and axes. */
#include "player_pad.h"

void player_pad_init_gtmain(PadState *);
void reset_player_pad_axes(PlayerPad *);

void clear_player_pad(PlayerPad *pad)
{
    pad->connected = 0;
    player_pad_init_gtmain(&pad->raw);
    pad->pressed = 0;
    pad->buttons = 0;
    reset_player_pad_axes(pad);
}
