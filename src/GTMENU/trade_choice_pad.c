/* Trade screen: a choice box's pad press: left/right move the choice, circle/cross accept,
 * triangle/square cancel. */
#include "menu_event.h"

void menu_play_sfx_gtmenu(int);

void trade_handle_choice_pad(MenuEvent *event, void (*adjust)(int), void (*accept)(void), void (*cancel)(void))
{
    if (event->type == MENU_EVENT_PAD_PRESS) {
        if ((event->buttons & 0x80) != 0) {
            adjust(-1);
        } else if ((event->buttons & 0x20) != 0) {
            adjust(1);
        } else if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            cancel();
        } else if ((event->buttons & 0x6000) != 0) {
            menu_play_sfx_gtmenu(5);
            accept();
        }
    }
}
