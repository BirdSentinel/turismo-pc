#include "vsync_list.h"

extern int g_gtmain_vsync_tick_count;
extern int g_gtmain_vsync_aux_counter;

void vsync_list_dispatch_gtend(void)
{
    struct VSyncNode *p = g_gtmain_vsync_cb_list_head;

    while (p != 0) {
        struct VSyncNode *next = p->next;
        if (p->fn != 0) {
            p->fn();
        }
        p = next;
    }
    g_gtmain_vsync_tick_count++;
    g_gtmain_vsync_aux_counter++;
}
