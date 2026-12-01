#include <sys/types.h>
#include <libapi.h>
extern char g_gtos_vsync_cb_head[];

void vsync_cb_unregister(int cb_node)
{
    int v1;
    int v2;
    int v3;

    EnterCriticalSection();
    v1 = *(int *)cb_node;
    v2 = *(int *)(cb_node + 4);
    v3 = v1 + 4;
    if (v1 == 0) {
        v3 = (int)g_gtos_vsync_cb_head;
    }
    *(int *)v3 = v2;
    if (v2 != 0) {
        *(int *)v2 = v1;
    }
    ExitCriticalSection();
}
