#ifndef VERSION_US
#include "vs_screen.h"

extern int g_gtmenu_vs_prev_handler;
extern int g_gtmenu_active_event_handler;
void vs_screen_event(int arg0);
void scroll_list_set_active_gtmenu();
void set_pad2_enabled();
void vs_screen_frame_eu(int arg0);

void vs_screen_enter(void)
{
    int *handler;

    set_pad2_enabled(1);
    handler = &g_gtmenu_active_event_handler;
    g_gtmenu_vs_prev_handler = *handler;
    scroll_list_set_active_gtmenu(1);
    *handler = (int)vs_screen_frame_eu;
    vs_screen_open();
}
#endif
