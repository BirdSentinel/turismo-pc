#include "menu_event.h"
#include "page_draw.h"

extern char g_gtmenu_trade_input_delay[];
void trade_draw_page(int ot);

void trade_draw(MenuEvent *event)
{
    short delay;

    if (event->type == MENU_EVENT_DRAW) {
        delay = *(short *)g_gtmenu_trade_input_delay;
        if (delay != 0) {
            *(short *)g_gtmenu_trade_input_delay = delay - 1;
        }
        trade_draw_page(event->param);
        draw_menu_page(event->param);
    }
}
