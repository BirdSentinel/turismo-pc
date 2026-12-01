/* Vsync callbacks: inserts a node into the list, after every node of lower or equal prio. */
#include "callback.h"

extern CbNode *g_gtos_vsync_cb_head;
void EnterCriticalSection();
void ExitCriticalSection();

void vsync_cb_register(CbNode *node)
{
    CbNode **link;
    CbNode *cur;
    CbNode *prev;
    unsigned int prio;

    EnterCriticalSection();
    link = &g_gtos_vsync_cb_head;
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
