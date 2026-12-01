#include "callback.h"
CbNode *g_gtos_vsync_cb_head = 0;
int g_gtos_vsync_cb_initialized = 0;
extern int g_gtos_session_vsync_ticks;
extern int g_gtos_global_vsync_ticks;
void vsync_cb_dispatch(void);
int ResetGraph();
void VSyncCallback(void (*)(void));

int vsync_list_init(void)
{
    if (g_gtos_vsync_cb_initialized != 0) {
        return -1;
    }
    g_gtos_vsync_cb_initialized = 1;
    g_gtos_session_vsync_ticks = 0;
    g_gtos_global_vsync_ticks = 0;
    ResetGraph();
    g_gtos_vsync_cb_head = 0;
    VSyncCallback(vsync_cb_dispatch);
    return 0;
}

