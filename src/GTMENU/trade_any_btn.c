/* Trade screen: any face button plays the confirm sound and runs the given action. */
#include "menu_event.h"

void menu_play_sfx_gtmenu(int id);

int trade_handle_any_btn(MenuEvent *event, int (*action)(void))
{
    int result;

    if (event->type == MENU_EVENT_PAD_PRESS) {
        result = event->buttons & 0xf000;
        if (result != 0) {
            menu_play_sfx_gtmenu(5);
            result = action();
        }
    } else {
        result = 0x18;
    }
    return result;
}
