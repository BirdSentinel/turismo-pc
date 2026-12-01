/* VSync hooks: runs every hook in list order and counts the frame. */
#include "vsync_hook.h"

void vsync_dispatch(void)
{
    struct VSyncNode *node = g_boot_vsync_list_head;

    while (node != 0) {
        struct VSyncNode *next = node->next;
        if (node->fn != 0) {
            node->fn();
        }
        node = next;
    }
    g_boot_session_vsync_ticks++;
    g_boot_global_vsync_ticks++;
}
