/* The vertical-blank callback: runs every routine on the list, then counts
   the frame. */

#include "vsync_list.h"

extern CbNode *g_gtend_vsync_cb_list_head;
extern int g_gtend_session_vsync_ticks;
extern int g_gtend_global_vsync_ticks;

void vsync_list_dispatch_gtend(void)
{
    CbNode *node = g_gtend_vsync_cb_list_head;

    while (node != 0) {
        CbNode *next = node->next;
        if (node->fn != 0) {
            node->fn();
        }
        node = next;
    }
    g_gtend_session_vsync_ticks++;
    g_gtend_global_vsync_ticks++;
}
