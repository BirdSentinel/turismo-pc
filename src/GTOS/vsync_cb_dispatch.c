#include "callback.h"
extern CbNode *g_gtos_vsync_cb_head;
extern int g_gtos_session_vsync_ticks;
extern int g_gtos_global_vsync_ticks;

void vsync_cb_dispatch(void)
{
    CbNode *p = g_gtos_vsync_cb_head;

    while (p != 0) {
        CbNode *next = p->next;
        if (p->fn != 0) {
            p->fn();
        }
        p = next;
    }
    g_gtos_session_vsync_ticks++;
    g_gtos_global_vsync_ticks++;
}
