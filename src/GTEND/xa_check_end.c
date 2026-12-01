#include <sys/types.h>
#include <libcd.h>

extern unsigned char g_gtend_cd_transfer_done;
extern unsigned char g_gtend_cd_cmd_state;
extern short g_gtend_xa_loop_flag;
extern int g_gtend_xa_current_lba;
extern int g_gtend_xa_sector_mask;
extern int g_gtend_xa_start_lba;
extern int g_gtend_xa_end_lba;
int xa_pause_to_idle(void);
int xa_pause_to_restart(void);

int xa_check_end(void *loc)
{
    unsigned int pos;
    unsigned int mask;
    unsigned int start;
    unsigned int end;
    unsigned char state;
    int done;

    pos = CdPosToInt(loc);
    mask = g_gtend_xa_sector_mask;
    start = g_gtend_xa_start_lba;
    end = g_gtend_xa_end_lba;
    pos = (pos & ~mask) | (start & mask);
    g_gtend_xa_current_lba = pos;
    {
        int r;
        if (pos < end) {
            r = 16;
            done = 0;
        } else {
            g_gtend_xa_current_lba = start;
            if (g_gtend_xa_loop_flag == 0) {
                r = xa_pause_to_idle();
            } else {
                r = xa_pause_to_restart();
            }
            done = 1;
        }
        state = r;
    }
    g_gtend_cd_transfer_done = done;
    g_gtend_cd_cmd_state = state;
    return state;
}
