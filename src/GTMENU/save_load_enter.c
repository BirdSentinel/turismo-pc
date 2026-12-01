#include "menu_event.h"

extern int g_gtmenu_saveload_prev_handler;
extern int g_gtmenu_active_event_handler;
void save_load_event(MenuEvent *event);
void save_load_open(int mode);

void save_load_enter(int mode)
{
    int *handler = &g_gtmenu_active_event_handler;
    int prev;

    prev = *handler;
    *handler = (int)save_load_event;
    g_gtmenu_saveload_prev_handler = prev;
    save_load_open(mode);
}
