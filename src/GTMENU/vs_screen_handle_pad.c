/* VS screen: pass a pad press or repeat to the player on that port once the input delay has run out. */
#include "menu_event.h"
#include "vs_screen.h"

void vs_player_input();

void vs_screen_handle_pad(VsState *vs, MenuEvent *event)
{
    int type;

    type = event->type;
    if (type == MENU_EVENT_PAD_PRESS || type == MENU_EVENT_PAD_REPEAT) {
        if (vs->input_delay == 0) {
            vs_player_input(vs, event, event->param);
        }
    }
}
