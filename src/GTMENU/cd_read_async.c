/* CD: asynchronous sector reads, stepped by libcd's sync and ready callbacks;
   each sector goes to the installed sector callback. */
#include <sys/types.h>
#include <libcd.h>
#include <libapi.h>
#include "cd_read_async.h"

extern unsigned int g_gtmenu_cd_read_bytes_rem;
extern char *g_gtmenu_cd_read_dst_ptr;
int cd_set_idle_callbacks();
int cd_handle_error_boot();
int cd_seek_current_sector();
int cd_stop_to_idle();
int cd_stop_for_retry();
int cd_check_disc_ready(void);
static void cd_read_ready_cb_gtmenu(unsigned char intr, int *result);

static void cd_read_sync_cb_gtmenu(unsigned char intr, int *result)
{
    int status;
    int op;
    int req;

    g_gtmenu_cd_last_intr_status = intr;
    status = *result;
    g_gtmenu_cd_last_status_word = status;
    if (intr != CdlComplete) {
        cd_handle_error_boot(intr, status);
        return;
    }
    op = g_gtmenu_cd_active_op;
    req = g_gtmenu_cd_pending_cmd;
    if (op != CD_OP_READN) {
        g_gtmenu_cd_pending_cmd = CD_REQ_NONE;
        switch (req) {
        case CD_REQ_RESTART:
            if (op == CD_OP_READING) {
                op = CD_OP_PAUSE_SEEK;
            } else {
                op = CD_OP_SEEK;
            }
            break;
        case CD_REQ_STOP:
            if (op == CD_OP_READING) {
                op = CD_OP_PAUSE_END;
            } else {
                op = CD_OP_END;
            }
            break;
        }
    }
    switch (op) {
    case CD_OP_END:
        op = cd_set_idle_callbacks();
        break;
    case CD_OP_SEEK:
        op = cd_seek_current_sector();
        break;
    case CD_OP_SETLOC:
        g_gtmenu_cd_mode_param[0] = CdlModeSpeed | CdlModeSize1;
        CdControlF(CdlSetmode, g_gtmenu_cd_mode_param);
        op = CD_OP_SETMODE;
        break;
    case CD_OP_SETMODE:
        CdReadyCallback((CdlCB)cd_read_ready_cb_gtmenu);
        CdControlF(CdlReadN, 0);
        op = CD_OP_READN;
        break;
    case CD_OP_READN:
        op = CD_OP_READING;
        break;
    case CD_OP_PAUSE_SEEK:
        op = cd_stop_for_retry();
        break;
    case CD_OP_PAUSE_END:
        op = cd_stop_to_idle();
        break;
    }
    g_gtmenu_cd_active_op = op;
}

static void cd_read_ready_cb_gtmenu(unsigned char intr, int *result)
{
    int header[32];
    int status;
    int req;
    int sector;

    g_gtmenu_cd_last_intr_status = intr;
    status = *result;
    req = g_gtmenu_cd_pending_cmd;
    g_gtmenu_cd_last_status_word = status;
    if (intr != CdlDataReady) {
        cd_handle_error_boot(intr, status);
        return;
    }
    switch (req) {
    case CD_REQ_RESTART:
        cd_stop_for_retry();
        return;
    case CD_REQ_STOP:
        cd_stop_to_idle();
        return;
    }
    CdGetSector(header, 3);
    sector = g_gtmenu_cd_cur_sector_lba;
    if (sector != CdPosToInt((CdlLOC *)header)) {
        g_gtmenu_cd_error_state = CD_ERR_POSITION;
        cd_stop_for_retry();
        return;
    }
    sector++;
    g_gtmenu_cd_cur_sector_lba = sector;
    if (g_gtmenu_cd_driver_state.sector_cb() != 0) {
        cd_stop_to_idle();
    }
}

int cd_read_default_sector_cb(void)
{
    unsigned int rem = g_gtmenu_cd_read_bytes_rem;
    char *dst = g_gtmenu_cd_read_dst_ptr;
    unsigned int chunk = 2048;

    if (rem < 2048) {
        chunk = (rem + 3) & ~3;
    }
    CdGetSector(dst, chunk >> 2);
    dst += chunk;
    rem -= chunk;
    g_gtmenu_cd_read_dst_ptr = dst;
    g_gtmenu_cd_read_bytes_rem = rem;
    return rem == 0;
}

static int cd_read_state_valid(int op)
{
    if (op == CD_OP_IDLE || (op >= CD_OP_END && op <= CD_OP_PAUSE_END)) {
        return 1;
    }
    return 0;
}

void cd_read_start_sector(int sector)
{
    unsigned char req;

    if (cd_check_disc_ready() != 0) {
        g_gtmenu_cd_error_state = CD_ERR_NO_DISC;
        return;
    }
    EnterCriticalSection();
    if (cd_read_state_valid(g_gtmenu_cd_active_op) != 0) {
        g_gtmenu_cd_cur_sector_lba = sector;
        req = CD_REQ_RESTART;
        if (g_gtmenu_cd_active_op == CD_OP_IDLE) {
            CdSyncCallback((CdlCB)cd_read_sync_cb_gtmenu);
            CdReadyCallback(0);
            cd_seek_current_sector();
            req = CD_REQ_NONE;
        }
        g_gtmenu_cd_pending_cmd = req;
    } else {
        g_gtmenu_cd_error_state = CD_ERR_BAD_STATE;
    }
    ExitCriticalSection();
}

static void cd_read_abort(void)
{
    unsigned char op;
    unsigned char req;

    EnterCriticalSection();
    op = g_gtmenu_cd_active_op;
    if (cd_read_state_valid(op) != 0) {
        req = CD_REQ_STOP;
        switch (op) {
        case CD_OP_READING:
            cd_stop_to_idle();
        case CD_OP_IDLE:
            req = CD_REQ_NONE;
            break;
        }
        g_gtmenu_cd_pending_cmd = req;
    }
    ExitCriticalSection();
}

int (*cd_read_set_sector_cb(int (*cb)(void)))(void)
{
    int (*prev)(void);

    prev = g_gtmenu_cd_driver_state.sector_cb;
    if (cb == 0) {
        cb = cd_read_default_sector_cb;
    }
    g_gtmenu_cd_driver_state.sector_cb = cb;
    return prev;
}
