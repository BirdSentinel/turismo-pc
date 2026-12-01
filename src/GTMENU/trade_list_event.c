/* The trade screen's car list: up and down move the selection, triangle or square leave
 * the screen, circle or cross take the highlighted car. */
#include "menu_event.h"
#include "scroll_list.h"

extern short g_gtmenu_trade_selected_opt;
void menu_play_sfx_gtmenu(int id);
void trade_select_car(void);
void trade_set_page(int idx);
void trade_close(void);
int scroll_list_get_slot(int secondary);

void trade_list_event(MenuEvent *event)
{
    ScrollList *list;
    int type;
    int buttons;
    int step;
    int sel;
    ItemList *items;
    int count;

    list = (ScrollList *)scroll_list_get_slot(0);
    type = event->type;
    if (type == MENU_EVENT_PAD_PRESS || type == MENU_EVENT_PAD_REPEAT) {
        buttons = event->buttons;
        step = 0 - (unsigned char)((buttons & 0x10) != 0);
        if ((buttons & 0x40) != 0) {
            step = 1;
        }
        if (step != 0) {
            sel = list->sel;
            items = list->items;
            sel += step;
            count = items->count;
            if (sel < 0 || sel >= count) {
                menu_play_sfx_gtmenu(6);
            } else {
                menu_play_sfx_gtmenu(0);
                list->sel = sel;
                g_gtmenu_trade_selected_opt = sel;
            }
        } else if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            trade_close();
        } else if ((event->buttons & 0x6000) != 0) {
            menu_play_sfx_gtmenu(5);
            trade_select_car();
            trade_set_page(4);
        }
    }
}
