struct Toc {
    unsigned char first;
    unsigned char last;
};

extern unsigned char cd_last_intr;
extern unsigned char g_gtmain_cd_status_code;
extern unsigned char g_gtmain_cd_active_cmd_state;
extern unsigned char g_gtmain_cd_toc_init_state;
extern unsigned char g_gtmain_cd_disc_type;
extern unsigned char g_gtmain_cd_toc_track_arg;
extern unsigned char g_gtmain_cd_default_mode_arg;
extern unsigned char g_gtmain_cd_initial_msf_arg;
extern int g_gtmain_cd_last_status;
extern struct Toc g_gtmain_cd_toc_table[];
void cd_reset_disc_state();
int bcd_to_uint();
int uint_to_bcd();
void cd_send_cmd();
void CdSyncCallback();
void CdReadyCallback();
void EnterCriticalSection();
void ExitCriticalSection();

static void cd_toc_sync_cb_gtmain(unsigned char status, unsigned char *res)
{
    int state = g_gtmain_cd_toc_init_state;
    int r0;
    int cmd;

    cd_last_intr = status;
    r0 = *(int *)res;
    cmd = g_gtmain_cd_active_cmd_state;
    g_gtmain_cd_active_cmd_state = 0;
    g_gtmain_cd_last_status = r0;
    if (r0 & 0x10) {
        cd_reset_disc_state();
        return;
    }
    if (cmd == 27) {
        if (r0 & 2) {
            g_gtmain_cd_toc_init_state = 2;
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
                g_gtmain_cd_toc_table[0].first = b;
                g_gtmain_cd_toc_table[0].last = res[2];
                g_gtmain_cd_toc_track_arg = b;
                state = 3;
            }
            break;
        case 29:
            {
                int t = g_gtmain_cd_toc_track_arg;
                if (t == 0) {
                    t = bcd_to_uint(g_gtmain_cd_toc_table[0].last) + 1;
                    state = 4;
                } else {
                    int next;
                    t = bcd_to_uint(t);
                    next = uint_to_bcd(t + 1);
                    if (g_gtmain_cd_toc_table[0].last < next) {
                        next = 0;
                    }
                    g_gtmain_cd_toc_track_arg = next;
                }
                g_gtmain_cd_toc_table[t].first = res[1];
                g_gtmain_cd_toc_table[t].last = res[2];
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
                g_gtmain_cd_disc_type = v;
                state = 7;
            }
            break;
        case 33:
            g_gtmain_cd_status_code = 0;
            state = 0;
            break;
        }
        g_gtmain_cd_toc_init_state = state;
    }
}

int cd_poll_disc_ready(void)
{
    void *arg = 0;
    int c;
    int state;

    EnterCriticalSection();
    c = g_gtmain_cd_active_cmd_state;
    state = g_gtmain_cd_toc_init_state;
    if (c == 0) {
        int n;
        switch (state) {
        case 1: c = 1; n = 27; break;
        case 2: c = 19; n = 28; break;
        case 3: c = 20; arg = &g_gtmain_cd_toc_track_arg; n = 29; break;
        case 4: c = 2; arg = &g_gtmain_cd_initial_msf_arg; n = 30; break;
        case 5: c = 14; arg = &g_gtmain_cd_default_mode_arg; n = 31; break;
        case 6: c = 6; n = 32; break;
        case 7: c = 9; n = 33; break;
        default: ExitCriticalSection();
        return state;
        }
        g_gtmain_cd_active_cmd_state = n;
        CdSyncCallback(cd_toc_sync_cb_gtmain);
        CdReadyCallback(0);
        cd_send_cmd((unsigned char)c, arg);
    }
ExitCriticalSection();
    return state;
}
