struct Toc {
    unsigned char first;
    unsigned char last;
};

extern unsigned char cd_intr;
extern unsigned char g_gtend_cd_error_code;
extern unsigned char g_gtend_cd_cmd_state;
extern unsigned char g_gtend_cd_probe_phase;
extern unsigned char g_gtend_cd_disc_type;
extern unsigned char g_gtend_cd_toc_track_bcd;
extern unsigned char g_gtend_cd_probe_mode_arg;
extern unsigned char k_gtend_cd_probe_loc;
extern int g_gtend_cd_last_result;
extern struct Toc g_gtend_cd_toc_entries[];
void cd_on_shell_open();
int bcd_to_int();
int int_to_bcd();
void cd_issue_cmd();
void CdSyncCallback();
void CdReadyCallback();
void EnterCriticalSection();
void ExitCriticalSection();

static void cd_probe_sync_callback(unsigned char status, unsigned char *res)
{
    int state = g_gtend_cd_probe_phase;
    int r0;
    int cmd;

    cd_intr = status;
    r0 = *(int *)res;
    cmd = g_gtend_cd_cmd_state;
    g_gtend_cd_cmd_state = 0;
    g_gtend_cd_last_result = r0;
    if (r0 & 0x10) {
        cd_on_shell_open();
        return;
    }
    if (cmd == 27) {
        if (r0 & 2) {
            g_gtend_cd_probe_phase = 2;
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
                g_gtend_cd_toc_entries[0].first = b;
                g_gtend_cd_toc_entries[0].last = res[2];
                g_gtend_cd_toc_track_bcd = b;
                state = 3;
            }
            break;
        case 29:
            {
                int t = g_gtend_cd_toc_track_bcd;
                if (t == 0) {
                    t = bcd_to_int(g_gtend_cd_toc_entries[0].last) + 1;
                    state = 4;
                } else {
                    int next;
                    t = bcd_to_int(t);
                    next = int_to_bcd(t + 1);
                    if (g_gtend_cd_toc_entries[0].last < next) {
                        next = 0;
                    }
                    g_gtend_cd_toc_track_bcd = next;
                }
                g_gtend_cd_toc_entries[t].first = res[1];
                g_gtend_cd_toc_entries[t].last = res[2];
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
                g_gtend_cd_disc_type = v;
                state = 7;
            }
            break;
        case 33:
            g_gtend_cd_error_code = 0;
            state = 0;
            break;
        }
        g_gtend_cd_probe_phase = state;
    }
}

int cd_probe_poll(void)
{
    void *arg = 0;
    int c;
    int state;

    EnterCriticalSection();
    c = g_gtend_cd_cmd_state;
    state = g_gtend_cd_probe_phase;
    if (c == 0) {
        int n;
        switch (state) {
        case 1: c = 1; n = 27; break;
        case 2: c = 19; n = 28; break;
        case 3: c = 20; arg = &g_gtend_cd_toc_track_bcd; n = 29; break;
        case 4: c = 2; arg = &k_gtend_cd_probe_loc; n = 30; break;
        case 5: c = 14; arg = &g_gtend_cd_probe_mode_arg; n = 31; break;
        case 6: c = 6; n = 32; break;
        case 7: c = 9; n = 33; break;
        default: ExitCriticalSection();
        return state;
        }
        g_gtend_cd_cmd_state = n;
        CdSyncCallback(cd_probe_sync_callback);
        CdReadyCallback(0);
        cd_issue_cmd((unsigned char)c, arg);
    }
ExitCriticalSection();
    return state;
}

asm("\t.rdata\n\t.word\t0\n");
