extern unsigned char cd_last_intr;
extern unsigned char g_gtos_cd_subrequest_state;
extern unsigned char cd_pending_cmd;
extern unsigned char cd_mode;
extern int g_gtos_cd_last_result_word;
extern int k_gtmain_footer_choice_right_rect;
extern unsigned char k_gtmain_transmission_left_rect;
void xa_stream_on_error(int, int);
int xa_stream_finish(void);
int xa_apply_filter(void);
int xa_pause_stop(void);
int xa_pause_loop(void);
int xa_check_end(void *);
int CdControlF();
int CdIntToPos();

void xa_stream_sync_cb(unsigned char a0, int *a1)
{
    unsigned char loc[4];
    int status;
    int state;
    int req;

    cd_last_intr = a0;
    status = *a1;
    g_gtos_cd_last_result_word = status;
    if (a0 != 2) {
        xa_stream_on_error(a0, status);
        return;
    }
    state = cd_pending_cmd;
    req = g_gtos_cd_subrequest_state;
    if (state != 14) {
        g_gtos_cd_subrequest_state = 0;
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
        state = xa_stream_finish();
        break;
    case 10:
        state = xa_apply_filter();
        break;
    case 11:
        {
            unsigned char *p = &cd_mode;
            *p = k_gtmain_transmission_left_rect;
            CdControlF(14, p);
        }
        state = 12;
        break;
    case 12:
        CdControlF(2, CdIntToPos(k_gtmain_footer_choice_right_rect, loc));
        state = 13;
        break;
    case 13:
        CdControlF(27, 0);
        state = 14;
        break;
    case 14:
        if (!(*(unsigned char *)a1 & 0x20)) {
            CdControlF(1, 0);
        } else {
            CdControlF(16, 0);
            state = 15;
        }
        break;
    case 15:
        state = xa_check_end(a1);
        break;
    case 16:
        break;
    case 17:
        state = xa_pause_loop();
        break;
    case 18:
        state = xa_pause_stop();
        break;
    }
    cd_pending_cmd = state;
}
