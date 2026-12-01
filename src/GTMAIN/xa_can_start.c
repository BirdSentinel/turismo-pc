/* XA streaming: whether the CD state lets the stream start (idle, or already an XA state). */
#include "xa_stream.h"

int xa_can_start(int state)
{
    if (state == XA_IDLE || (state >= XA_WAIT_STOP_PAUSE && state <= XA_STOP)) {
        return 1;
    }
    return 0;
}
