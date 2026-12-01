#include <sys/types.h>
#include <libcd.h>

extern unsigned char cd_intr;
extern unsigned char g_gtend_cd_pending_req;
extern unsigned char g_gtend_cd_cmd_state;
extern unsigned char g_gtend_cd_mode_param;
extern int g_gtend_cd_last_result;
extern int g_gtend_xa_current_lba;
extern unsigned char g_gtend_xa_cd_mode;
void cd_disk_error(unsigned char, int);
int xa_finish_idle(void);
int xa_start_filter(void);
int xa_pause_to_idle(void);
int xa_pause_to_restart(void);
int xa_check_end(void *);

void cd_sync_callback(unsigned char intr, int *result)
{
    CdlLOC loc;
    int status;
    int state;
    int req;

    cd_intr = intr;
    status = *result;
    g_gtend_cd_last_result = status;
    if (intr != CdlComplete) {
        cd_disk_error(intr, status);
        return;
    }
    state = g_gtend_cd_cmd_state;
    req = g_gtend_cd_pending_req;
    if (state != 14) {
        g_gtend_cd_pending_req = 0;
        switch (req) {
        case 1:
            switch (state) {
            case 9:
                state = 10;
                break;
            case 15:
            case 16:
                state = 17;
                break;
            }
            break;
        case 2:
            switch (state) {
            case 15:
            case 16:
                state = 18;
                break;
            default:
                state = 9;
                break;
            }
            break;
        }
    }
    switch (state) {
    case 9:
        state = xa_finish_idle();
        break;
    case 10:
        state = xa_start_filter();
        break;
    case 11:
        {
            unsigned char *p = &g_gtend_cd_mode_param;
            *p = g_gtend_xa_cd_mode;
            CdControlF(CdlSetmode, p);
        }
        state = 12;
        break;
    case 12:
        CdControlF(CdlSetloc, (u_char *)CdIntToPos(g_gtend_xa_current_lba, &loc));
        state = 13;
        break;
    case 13:
        CdControlF(CdlReadS, 0);
        state = 14;
        break;
    case 14:
        if (!(*(unsigned char *)result & CdlStatRead)) {
            CdControlF(CdlNop, 0);
        } else {
            CdControlF(CdlGetlocL, 0);
            state = 15;
        }
        break;
    case 15:
        state = xa_check_end(result);
        break;
    case 16:
        break;
    case 17:
        state = xa_pause_to_restart();
        break;
    case 18:
        state = xa_pause_to_idle();
        break;
    }
    g_gtend_cd_cmd_state = state;
}
