/* Car-spec page event handler: draw it, close it on triangle or square, run its links on circle or cross. */
#include "page_draw.h"

#include "menu_event.h"

void car_spec_draw(void);
void menu_play_sfx_gtmenu(int);
void car_spec_close(void);
int car_spec_command(void);

void car_spec_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        car_spec_draw();
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            car_spec_close();
        } else if ((event->buttons & 0x6000) != 0) {
            car_spec_command();
        }
        break;
    }
}
