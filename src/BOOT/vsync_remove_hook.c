/* Unlinks a hook from the VSync hook list. */
#include <sys/types.h>
#include <libapi.h>

#include "vsync_hook.h"

void vsync_remove_hook(struct VSyncNode *node)
{
    struct VSyncNode *prev;
    struct VSyncNode *next;
    struct VSyncNode **link;

    EnterCriticalSection();
    prev = node->prev;
    next = node->next;
    link = &prev->next;
    if (prev == 0) {
        link = &g_boot_vsync_list_head;
    }
    *link = next;
    if (next != 0) {
        next->prev = prev;
    }
    ExitCriticalSection();
}
