#include <sys/types.h>
#include <libcd.h>

extern unsigned char g_gtend_cd_transfer_done;
void cd_sync_callback(unsigned char intr, int *result);
void cd_ready_callback(unsigned char intr, int *result);

void xa_install_callbacks(void)
{
    g_gtend_cd_transfer_done = 0;
    CdSyncCallback((int)cd_sync_callback);
    CdReadyCallback(cd_ready_callback);
}
