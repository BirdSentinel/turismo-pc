#include "page_draw.h"

#include "menu_event.h"

extern short *g_gtmenu_vs_state_ptr;
void menu_play_sfx_gtmenu(int);
void vs_screen_close(void);
void vs_set_selection(void);
void vs_start_battle(void);

void vs_course_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        if (*g_gtmenu_vs_state_ptr != 0) {
            (*g_gtmenu_vs_state_ptr)--;
        }
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            vs_screen_close();
        } else if ((event->buttons & 0x6000) != 0) {
            menu_play_sfx_gtmenu(5);
            vs_set_selection();
            vs_start_battle();
        }
        break;
    }
}
