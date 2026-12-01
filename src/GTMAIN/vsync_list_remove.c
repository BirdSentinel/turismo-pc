/* VSync callback list: unlinks a node. */
#include <sys/types.h>
#include <libapi.h>
#include "vsync_list.h"

void vsync_list_remove(struct VSyncNode *node)
{
    struct VSyncNode *prev;
    struct VSyncNode *next;
    struct VSyncNode **link;

    EnterCriticalSection();
    prev = node->prev;
    next = node->next;
    link = &prev->next;
    if (prev == 0) {
        link = &g_gtmain_vsync_cb_list_head;
    }
    *link = next;
    if (next != 0) {
        next->prev = prev;
    }
    ExitCriticalSection();
}
