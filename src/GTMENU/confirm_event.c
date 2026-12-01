/* Confirm dialog event handler: draw the dialog, and on circle or cross run the clicked command. */
#include "page_draw.h"

#include "menu_event.h"

void confirm_draw(void);
int confirm_command(void);

void confirm_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        confirm_draw();
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x6000) != 0) {
            confirm_command();
        }
        break;
    }
}
