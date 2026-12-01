#ifndef XA_STREAM_H
#define XA_STREAM_H

#include <sys/types.h>
#include <libcd.h>

enum {
    XA_IDLE = 0,
    XA_WAIT_STOP_PAUSE = 9,
    XA_WAIT_RESTART_PAUSE,
    XA_WAIT_FILTER,
    XA_WAIT_MODE,
    XA_WAIT_SETLOC,
    XA_WAIT_READ,
    XA_WAIT_GETLOC,
    XA_READING,
    XA_RESTART,
    XA_STOP
};

enum {
    XA_REQUEST_NONE = 0,
    XA_REQUEST_RESTART,
    XA_REQUEST_STOP
};

int xa_restore_cd_callbacks(void);
void xa_set_cd_callbacks(void);
void xa_ready_callback(u_char intr, u_char *result);
int xa_can_start(int state);
void xa_pause(void);
int xa_send_filter(void);
int xa_pause_for_stop(void);
int xa_pause_for_restart(void);
int gtmain_xa_check_end(CdlLOC *loc);
void xa_handle_disc_error(u_char intr, int flags);
void xa_sync_callback(u_char intr, u_char *result);

#endif
