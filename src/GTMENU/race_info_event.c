/* The race-info screen's event handler: draw, or close on triangle/square and act on circle/cross. */
#include "page_draw.h"

#include "menu_event.h"

void race_info_draw(int);
void menu_play_sfx_gtmenu(int);
void race_info_close(void);
void race_info_command(void);

void race_info_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        race_info_draw(event->param);
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            race_info_close();
        } else if ((event->buttons & 0x6000) != 0) {
            race_info_command();
        }
        break;
    }
}
