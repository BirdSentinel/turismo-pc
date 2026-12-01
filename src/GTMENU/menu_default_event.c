#include "page_draw.h"

#include "menu_event.h"

extern int g_gtmenu_cur_page_sub_id;
int menu_play_sfx_gtmenu();
int scroll_list_activate_gtmenu();
int scroll_list_has_items_gtmenu();
int load_menu_page();
int on_menu_page_enter();
int dispatch_menu_command();
char *get_back_page();
int title_timeout();

void menu_default_event(MenuEvent *event)
{
    unsigned int type;
    unsigned int state;

    type = event->type;
    state = *(unsigned short *)&g_gtmenu_cur_page_sub_id;
    switch (type) {
    case MENU_EVENT_DRAW:
        draw_menu_page(event->param);
        title_timeout();
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            if (get_back_page() != 0) {
                menu_play_sfx_gtmenu(3);
                on_menu_page_enter(get_back_page());
                load_menu_page(get_back_page());
            } else {
                menu_play_sfx_gtmenu(6);
            }
        } else if ((event->buttons & 0x6000) != 0) {
            dispatch_menu_command();
        } else if ((event->buttons & 0x20) != 0 && state == 0x39) {
            if (scroll_list_has_items_gtmenu(0) != 0) {
                scroll_list_activate_gtmenu(2);
            }
        }
        break;
    case MENU_EVENT_PAD_RELEASE:
    default:
        break;
    }
}
