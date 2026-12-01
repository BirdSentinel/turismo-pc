/* XA streaming: the CD ready callback; hands each sector header to the hook, else checks the range end. */
#include "xa_stream.h"

typedef int (*SectorCallback)(u_char intr, u_char *result, CdlLOC *header);

extern SectorCallback g_gtmain_xa_sector_callback;
extern u_char cd_last_intr;
extern u_char g_gtmain_xa_pending_request;
extern u_char g_gtmain_cd_active_cmd_state;
extern int g_gtmain_cd_last_status;

void xa_ready_callback(u_char intr, u_char *result)
{
    CdlLOC header;
    int handled;
    int state;
    SectorCallback callback;
    int status;

    cd_last_intr = intr;
    status = *(int *)result;
    g_gtmain_cd_last_status = status;
    if (intr != CdlDataReady) {
        xa_handle_disc_error(intr, status);
        return;
    }

    CdGetSector(&header, 1);
    callback = g_gtmain_xa_sector_callback;
    state = g_gtmain_cd_active_cmd_state;
    handled = 0;
    if (callback != 0) {
        handled = callback(intr, result, &header);
        if (handled != 0) {
            g_gtmain_xa_pending_request = XA_REQUEST_STOP;
            if (state == XA_READING) {
                xa_pause_for_stop();
            }
        }
    }
    if (handled == 0 && (header.second & 0x80) == 0 && state == XA_READING) {
        gtmain_xa_check_end(&header);
    }
}
