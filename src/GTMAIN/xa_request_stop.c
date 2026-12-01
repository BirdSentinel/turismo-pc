/* XA streaming: ask the CD callback to stop the stream. */
#include "xa_stream.h"

extern unsigned char g_gtmain_xa_pending_request;
int cd_check_xa_status();
void xa_request_stop(void)
{
    g_gtmain_xa_pending_request = XA_REQUEST_STOP;
    cd_check_xa_status(1);
}
