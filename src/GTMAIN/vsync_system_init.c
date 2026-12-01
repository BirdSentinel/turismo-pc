#include "vsync_list.h"

struct VSyncNode *g_gtmain_vsync_cb_list_head = 0;
int g_gtmain_vsync_mgr_initialized = 0;
extern int g_gtmain_vsync_tick_count;
extern int g_gtmain_vsync_aux_counter;
void vsync_list_dispatch_gtend(void);
void ResetGraph(void);
void VSyncCallback(void (*)(void));

int vsync_system_init(void)
{
    if (g_gtmain_vsync_mgr_initialized != 0) {
        return -1;
    }
    g_gtmain_vsync_mgr_initialized = 1;
    g_gtmain_vsync_tick_count = 0;
    g_gtmain_vsync_aux_counter = 0;
    ResetGraph();
    g_gtmain_vsync_cb_list_head = 0;
    VSyncCallback(vsync_list_dispatch_gtend);
    return 0;
}
