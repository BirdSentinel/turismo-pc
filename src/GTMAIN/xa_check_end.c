#include "xa_stream.h"

extern u_char g_gtmain_xa_track_finished_flag;
extern u_char g_gtmain_cd_active_cmd_state;
extern short xa_repeat;
extern int g_gtmain_xa_cur_sector;
extern int g_gtmain_xa_sector_mask;
extern int g_gtmain_xa_start_sector;
extern int g_gtmain_xa_end_sector;

int gtmain_xa_check_end(CdlLOC *loc)
{
    unsigned int pos;
    unsigned int mask;
    unsigned int start;
    unsigned int end;
    u_char state;
    int done;
    int next;

    pos = CdPosToInt(loc);
    mask = g_gtmain_xa_sector_mask;
    start = g_gtmain_xa_start_sector;
    end = g_gtmain_xa_end_sector;
    pos = (pos & ~mask) | (start & mask);
    g_gtmain_xa_cur_sector = pos;
    if (pos < end) {
        next = XA_READING;
        done = 0;
    } else {
        g_gtmain_xa_cur_sector = start;
        if (xa_repeat == 0) {
            next = xa_pause_for_stop();
        } else {
            next = xa_pause_for_restart();
        }
        done = 1;
    }
    state = next;
    g_gtmain_xa_track_finished_flag = done;
    g_gtmain_cd_active_cmd_state = state;
    return state;
}
