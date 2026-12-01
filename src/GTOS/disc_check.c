struct Toc {
    unsigned char first;
    unsigned char last;
};

extern unsigned char cd_last_intr;
extern unsigned char g_gtos_cd_drive_ready_state;
extern unsigned char cd_pending_cmd;
extern unsigned char disc_check_state;
extern unsigned char disc_check_result;
extern unsigned char disc_check_track;
extern unsigned char disc_check_mode;
extern unsigned char disc_check_loc;
extern int g_gtos_cd_last_result_word;
extern struct Toc g_gtos_cd_toc_info[];
void disc_check_reset();
int bcd_to_int();
int int_to_bcd();
void cd_send_cmd();
int CdSyncCallback();
int CdReadyCallback();
void EnterCriticalSection();
void ExitCriticalSection();

static void disc_check_sync_cb(unsigned char status, unsigned char *res)
{
    int state = disc_check_state;
    int r0;
    int cmd;

    cd_last_intr = status;
    r0 = *(int *)res;
    cmd = cd_pending_cmd;
    cd_pending_cmd = 0;
    g_gtos_cd_last_result_word = r0;
    if (r0 & 0x10) {
        disc_check_reset();
        return;
    }
    if (cmd == 27) {
        if (r0 & 2) {
            disc_check_state = 2;
        }
        return;
    }
    if (status == 2 || (status == 5 && cmd == 32)) {
        switch (cmd) {
        case 27:
            state = 2;
            break;
        case 28:
            {
                unsigned char b = res[1];
                g_gtos_cd_toc_info[0].first = b;
                g_gtos_cd_toc_info[0].last = res[2];
                disc_check_track = b;
                state = 3;
            }
            break;
        case 29:
            {
                int t = disc_check_track;
                if (t == 0) {
                    t = bcd_to_int(g_gtos_cd_toc_info[0].last) + 1;
                    state = 4;
                } else {
                    int next;
                    t = bcd_to_int(t);
                    next = int_to_bcd(t + 1);
                    if (g_gtos_cd_toc_info[0].last < next) {
                        next = 0;
                    }
                    disc_check_track = next;
                }
                g_gtos_cd_toc_info[t].first = res[1];
                g_gtos_cd_toc_info[t].last = res[2];
            }
            break;
        case 30:
            state = 5;
            break;
        case 31:
            state = 6;
            break;
        case 32:
            {
                int v = 1;
                if ((r0 & 0x4001) != 0x4001) {
                    v = 2;
                }
                disc_check_result = v;
                state = 7;
            }
            break;
        case 33:
            g_gtos_cd_drive_ready_state = 0;
            state = 0;
            break;
        }
        disc_check_state = state;
    }
}

int disc_check_step(void)
{
    void *arg = 0;
    int c;
    int state;

    EnterCriticalSection();
    c = cd_pending_cmd;
    state = disc_check_state;
    if (c == 0) {
        int n;
        switch (state) {
        case 1: c = 1; n = 27; break;
        case 2: c = 19; n = 28; break;
        case 3: c = 20; arg = &disc_check_track; n = 29; break;
        case 4: c = 2; arg = &disc_check_loc; n = 30; break;
        case 5: c = 14; arg = &disc_check_mode; n = 31; break;
        case 6: c = 6; n = 32; break;
        case 7: c = 9; n = 33; break;
        default: ExitCriticalSection();
        return state;
        }
        cd_pending_cmd = n;
        CdSyncCallback(disc_check_sync_cb);
        CdReadyCallback(0);
        cd_send_cmd((unsigned char)c, arg);
    }
ExitCriticalSection();
    return state;
}
