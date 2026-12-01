#include "vsync_list.h"

extern struct VSyncNode *g_gtmenu_vsync_list_head;
extern int g_gtmenu_vsync_session_frames;
extern int g_gtmenu_vsync_tick_counter;

void vsync_cb_dispatch(void)
{
    struct VSyncNode *p = g_gtmenu_vsync_list_head;

    while (p != 0) {
        struct VSyncNode *next = p->next;
        if (p->fn != 0) {
            p->fn();
        }
        p = next;
    }
    g_gtmenu_vsync_session_frames++;
    g_gtmenu_vsync_tick_counter++;
}
