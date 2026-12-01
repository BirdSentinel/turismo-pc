#ifdef VERSION_US
#include <sys/types.h>
#include <libcd.h>
extern int g_gtos_cd_ready_done_flag_us;
int xa_stream_sync_cb();
void xa_stream_ready_cb();

void xa_install_callbacks_us(void)
{
    *(char *)&g_gtos_cd_ready_done_flag_us = 0;
    CdSyncCallback((int)xa_stream_sync_cb);
    CdReadyCallback((int)xa_stream_ready_cb);
}
#endif
