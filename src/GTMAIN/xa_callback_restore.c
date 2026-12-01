#include "xa_stream.h"

extern u_char g_gtmain_cd_active_cmd_state;
int cd_default_sync_cb(int, int);

int xa_restore_cd_callbacks(void)
{
    CdSyncCallback((CdlCB)cd_default_sync_cb);
    CdReadyCallback(0);
    g_gtmain_cd_active_cmd_state = XA_IDLE;
    return XA_IDLE;
}
