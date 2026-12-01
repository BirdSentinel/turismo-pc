extern unsigned char g_gtos_cd_read_error_flag;
extern unsigned char cd_pending_cmd;
extern short g_gtos_xa_loop_enabled;
extern int k_gtmain_footer_choice_right_rect;
extern int g_gtos_xa_interleave_mask;
extern int k_gtmain_footer_backdrop_rect;
extern int g_gtos_xa_track_end_lba;
int xa_pause_stop(void);
int xa_pause_loop(void);
int CdPosToInt();

int xa_check_end(void *loc)
{
    unsigned int pos;
    unsigned int mask;
    unsigned int start;
    unsigned int end;
    unsigned char state;
    int done;

    pos = CdPosToInt(loc);
    mask = g_gtos_xa_interleave_mask;
    start = k_gtmain_footer_backdrop_rect;
    end = g_gtos_xa_track_end_lba;
    pos = (pos & ~mask) | (start & mask);
    k_gtmain_footer_choice_right_rect = pos;
    {
        int r;
        if (pos < end) {
            r = 16;
            done = 0;
        } else {
            k_gtmain_footer_choice_right_rect = start;
            if (g_gtos_xa_loop_enabled == 0) {
                r = xa_pause_stop();
            } else {
                r = xa_pause_loop();
            }
            done = 1;
        }
        state = r;
    }
    g_gtos_cd_read_error_flag = done;
    cd_pending_cmd = state;
    return state;
}
