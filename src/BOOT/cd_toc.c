/* Reads the disc's table of contents one command at a time: CdlGetTN, CdlGetTD for
   each track and the lead-out, then a seek and read of the first sector. */

/* Entry 0 holds CdlGetTN's first and last track; entry n holds track n's start
   as CdlGetTD answers it, and the entry after the last track the lead-out. BCD. */
struct CdTocEntry {
    unsigned char first;    /* entry 0: first track; else minute */
    unsigned char last;     /* entry 0: last track; else second */
};

extern unsigned char g_boot_cd_intr_status;
extern unsigned char g_boot_cd_err_code;
extern unsigned char g_boot_cd_io_state;
extern unsigned char g_boot_cd_init_phase;
extern unsigned char g_boot_cd_disc_type;
unsigned char g_boot_cd_toc_track = 0;    /* BCD track for CdlGetTD; 0: the lead-out */
int g_boot_cd_toc_mode = 0;                /* CdlSetmode parameter */
int g_boot_cd_toc_loc = 0x200;             /* CdlSetloc parameter: 00:02:00, the first sector */
extern int g_boot_cd_result;
extern struct CdTocEntry g_boot_cd_toc_entries[104];
void cd_reset_disc_state();
int bcd_to_uint();
int uint_to_bcd();
void cd_issue_cmd();
void CdSyncCallback();
void CdReadyCallback();
void EnterCriticalSection();
void ExitCriticalSection();

static void cd_toc_sync_cb(unsigned char status, unsigned char *res)
{
    int state = g_boot_cd_init_phase;
    int result;
    int cmd;

    g_boot_cd_intr_status = status;
    result = *(int *)res;
    cmd = g_boot_cd_io_state;
    g_boot_cd_io_state = 0;
    g_boot_cd_result = result;
    if (result & 0x10) {
        cd_reset_disc_state();
        return;
    }
    if (cmd == 27) {
        if (result & 2) {
            g_boot_cd_init_phase = 2;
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
                unsigned char first = res[1];
                g_boot_cd_toc_entries[0].first = first;
                g_boot_cd_toc_entries[0].last = res[2];
                g_boot_cd_toc_track = first;
                state = 3;
            }
            break;
        case 29:
            {
                int track = g_boot_cd_toc_track;
                if (track == 0) {
                    track = bcd_to_uint(g_boot_cd_toc_entries[0].last) + 1;
                    state = 4;
                } else {
                    int next;
                    track = bcd_to_uint(track);
                    next = uint_to_bcd(track + 1);
                    if (g_boot_cd_toc_entries[0].last < next) {
                        next = 0;
                    }
                    g_boot_cd_toc_track = next;
                }
                g_boot_cd_toc_entries[track].first = res[1];
                g_boot_cd_toc_entries[track].last = res[2];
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
                int type = 1;
                if ((result & 0x4001) != 0x4001) {
                    type = 2;
                }
                g_boot_cd_disc_type = type;
                state = 7;
            }
            break;
        case 33:
            g_boot_cd_err_code = 0;
            state = 0;
            break;
        }
        g_boot_cd_init_phase = state;
    }
}

int cd_toc_step_boot(void)
{
    void *param = 0;
    int com;
    int state;

    EnterCriticalSection();
    com = g_boot_cd_io_state;
    state = g_boot_cd_init_phase;
    if (com == 0) {
        int op;
        switch (state) {
        case 1:
            com = 1;
            op = 27;
            break;
        case 2:
            com = 19;
            op = 28;
            break;
        case 3:
            com = 20;
            param = &g_boot_cd_toc_track;
            op = 29;
            break;
        case 4:
            com = 2;
            param = &g_boot_cd_toc_loc;
            op = 30;
            break;
        case 5:
            com = 14;
            param = &g_boot_cd_toc_mode;
            op = 31;
            break;
        case 6:
            com = 6;
            op = 32;
            break;
        case 7:
            com = 9;
            op = 33;
            break;
        default:
            ExitCriticalSection();
            return state;
        }
        g_boot_cd_io_state = op;
        CdSyncCallback(cd_toc_sync_cb);
        CdReadyCallback(0);
        cd_issue_cmd((unsigned char)com, param);
    }
ExitCriticalSection();
    return state;
}

asm("\t.rdata\n\t.word\t0\n");
