/* Unlinks a routine from the vertical-blank list. */

#include <sys/types.h>
#include <libapi.h>
#include "vsync_list.h"

extern CbNode *g_gtend_vsync_cb_list_head;

void vsync_list_remove(CbNode *node)
{
    CbNode *prev;
    CbNode *next;
    CbNode **link;

    EnterCriticalSection();
    prev = node->prev;
    next = node->next;
    link = &prev->next;
    if (prev == 0) {
        link = &g_gtend_vsync_cb_list_head;
    }
    *link = next;
    if (next != 0) {
        next->prev = prev;
    }
    ExitCriticalSection();
}
