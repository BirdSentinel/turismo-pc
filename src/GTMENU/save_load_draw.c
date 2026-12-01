#include "menu_event.h"
#include "page_draw.h"
#include "save_load_state.h"

void save_load_draw_page(int ot);

void save_load_draw(MenuEvent *event)
{
    if (event->type == MENU_EVENT_DRAW) {
        if (g_gtmenu_saveload_state.wait != 0) {
            g_gtmenu_saveload_state.wait--;
        }
        save_load_draw_page(event->param);
        draw_menu_page(event->param);
    }
}
