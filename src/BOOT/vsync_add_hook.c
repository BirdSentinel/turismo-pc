#include "vsync_hook.h"

void EnterCriticalSection();
void ExitCriticalSection();

void vsync_add_hook(struct VSyncNode *node)
{
    struct VSyncNode **link;
    struct VSyncNode *cur;
    struct VSyncNode *prev;
    unsigned int prio;

    EnterCriticalSection();
    link = &g_boot_vsync_list_head;
    cur = *link;
    prio = node->prio;
    prev = 0;
    while (cur != 0) {
        if (prio < cur->prio) {
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    node->prev = prev;
    node->next = cur;
    if (prev != 0) {
        link = &prev->next;
        prev->next = node;
    }
    if (cur != 0) {
        cur->prev = node;
    }
    *link = node;
    ExitCriticalSection();
}
