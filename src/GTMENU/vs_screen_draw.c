/* The VS screen's draw event: counts down the input delay and draws the panels and the page. */
#include "menu_event.h"
#include "page_draw.h"
#include "vs_screen.h"

void vs_draw_players(VsState *, int);

void vs_screen_draw(VsState *vs, MenuEvent *event)
{
    if (event->type == MENU_EVENT_DRAW) {
        if (vs->input_delay != 0) {
            vs->input_delay--;
        }
        vs_draw_players(vs, event->param);
        draw_menu_page(event->param);
    }
}
