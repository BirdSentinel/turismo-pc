struct Toc {
    unsigned char first;
    unsigned char last;
};

extern unsigned char g_gtmenu_cd_last_intr_status;
extern unsigned char g_gtmenu_cd_error_state;
extern unsigned char g_gtmenu_cd_active_op;
extern unsigned char g_gtmenu_cd_probe_fsm_state;
extern unsigned char g_gtmenu_cd_disc_ready_state;
unsigned char g_gtmenu_cd_toc_cur_track_bcd = 0;
int g_gtmenu_cd_setmode_arg = 0;
int g_gtmenu_cd_seek_loc_arg = 0x200;
char k_gtmenu_carinf_filename[12] = "carinf.file";
extern int g_gtmenu_cd_last_status_word;
extern struct Toc g_gtmenu_cd_toc_entries[104];
void cd_on_lid_open();
int bcd_to_uint();
int uint_to_bcd();
void cd_send_cmd_async();
void CdSyncCallback();
void CdReadyCallback();
void EnterCriticalSection();
void ExitCriticalSection();

static void cd_toc_sync_cb(unsigned char status, unsigned char *res)
{
    int state = g_gtmenu_cd_probe_fsm_state;
    int r0;
    int cmd;

    g_gtmenu_cd_last_intr_status = status;
    r0 = *(int *)res;
    cmd = g_gtmenu_cd_active_op;
    g_gtmenu_cd_active_op = 0;
    g_gtmenu_cd_last_status_word = r0;
    if (r0 & 0x10) {
        cd_on_lid_open();
        return;
    }
    if (cmd == 27) {
        if (r0 & 2) {
            g_gtmenu_cd_probe_fsm_state = 2;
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
                g_gtmenu_cd_toc_entries[0].first = b;
                g_gtmenu_cd_toc_entries[0].last = res[2];
                g_gtmenu_cd_toc_cur_track_bcd = b;
                state = 3;
            }
            break;
        case 29:
            {
                int t = g_gtmenu_cd_toc_cur_track_bcd;
                if (t == 0) {
                    t = bcd_to_uint(g_gtmenu_cd_toc_entries[0].last) + 1;
                    state = 4;
                } else {
                    int next;
                    t = bcd_to_uint(t);
                    next = uint_to_bcd(t + 1);
                    if (g_gtmenu_cd_toc_entries[0].last < next) {
                        next = 0;
                    }
                    g_gtmenu_cd_toc_cur_track_bcd = next;
                }
                g_gtmenu_cd_toc_entries[t].first = res[1];
                g_gtmenu_cd_toc_entries[t].last = res[2];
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
                g_gtmenu_cd_disc_ready_state = v;
                state = 7;
            }
            break;
        case 33:
            g_gtmenu_cd_error_state = 0;
            state = 0;
            break;
        }
        g_gtmenu_cd_probe_fsm_state = state;
    }
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");

int cd_check_disc_ready(void)
{
    void *arg = 0;
    int c;
    int state;

    EnterCriticalSection();
    c = g_gtmenu_cd_active_op;
    state = g_gtmenu_cd_probe_fsm_state;
    if (c == 0) {
        int n;
        switch (state) {
        case 1:
            c = 1;
            n = 27;
            break;
        case 2:
            c = 19;
            n = 28;
            break;
        case 3:
            c = 20;
            arg = &g_gtmenu_cd_toc_cur_track_bcd;
            n = 29;
            break;
        case 4:
            c = 2;
            arg = &g_gtmenu_cd_seek_loc_arg;
            n = 30;
            break;
        case 5:
            c = 14;
            arg = &g_gtmenu_cd_setmode_arg;
            n = 31;
            break;
        case 6:
            c = 6;
            n = 32;
            break;
        case 7:
            c = 9;
            n = 33;
            break;
        default:
            ExitCriticalSection();
            return state;
        }
        g_gtmenu_cd_active_op = n;
        CdSyncCallback(cd_toc_sync_cb);
        CdReadyCallback(0);
        cd_send_cmd_async((unsigned char)c, arg);
    }
ExitCriticalSection();
    return state;
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");
