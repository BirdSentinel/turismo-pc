/* The vertical-blank routine list: started empty with the tick counters cleared,
   and kept in ascending prio as routines are added. */
#include "vsync_list.h"

CbNode *g_gtend_vsync_cb_list_head = 0;
int g_gtend_vsync_cb_initialized = 0;
extern int g_gtend_session_vsync_ticks;
extern int g_gtend_global_vsync_ticks;
void vsync_list_dispatch_gtend(void);
void ResetGraph(void);
void VSyncCallback(void (*)(void));
void EnterCriticalSection(void);
void ExitCriticalSection(void);

int vsync_list_init(void)
{
    if (g_gtend_vsync_cb_initialized != 0) {
        return -1;
    }
    g_gtend_vsync_cb_initialized = 1;
    g_gtend_session_vsync_ticks = 0;
    g_gtend_global_vsync_ticks = 0;
    ResetGraph();
    g_gtend_vsync_cb_list_head = 0;
    VSyncCallback(vsync_list_dispatch_gtend);
    return 0;
}

void vsync_list_add(CbNode *node)
{
    CbNode **link;
    CbNode *cur;
    CbNode *prev;
    unsigned int prio;

    EnterCriticalSection();
    link = &g_gtend_vsync_cb_list_head;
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
