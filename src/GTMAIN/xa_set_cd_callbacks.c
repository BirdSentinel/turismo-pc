/* XA streaming: install the stream's CD sync and ready callbacks. */
#include "xa_stream.h"

extern u_char g_gtmain_xa_track_finished_flag;

void xa_set_cd_callbacks(void)
{
    g_gtmain_xa_track_finished_flag = 0;
    CdSyncCallback(xa_sync_callback);
    CdReadyCallback(xa_ready_callback);
}
