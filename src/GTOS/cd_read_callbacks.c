extern unsigned char cd_last_intr;
extern unsigned char g_gtos_cd_subrequest_state;
extern unsigned char g_gtos_cd_drive_ready_state;
extern unsigned char cd_pending_cmd;
extern char cd_mode[];
int cd_read_copy_sector(void);
int (*g_gtos_cd_sector_callback)(void) = cd_read_copy_sector;
extern int g_gtos_cd_last_result_word;
extern unsigned int g_gtos_cd_read_rem_bytes;
extern int g_gtos_cd_read_cur_lba;
extern char *g_gtos_cd_read_dst_ptr;
int disc_check_step();
int cd_read_finish();
int cd_read_on_error();
int cd_read_seek_gtos();
int cd_read_pause_stop();
int cd_read_pause_reseek();
void cd_read_ready_cb_boot(unsigned char a0, int *a1);
int CdSyncCallback();
int CdReadyCallback();
int CdControlF();
int CdGetSector();
int CdPosToInt();
void EnterCriticalSection();
void ExitCriticalSection();

static void cd_read_sync_cb_gtos(int intr_status, int result_buf)
{
    int v1;
    int v2;
    int v3;
    int v4;

    cd_last_intr = intr_status;
    v1 = intr_status & 0xff;
    v2 = *(int *)result_buf;
    g_gtos_cd_last_result_word = v2;
    if (v1 != 2) {
        cd_read_on_error(v1, v2);
    } else {
        v3 = cd_pending_cmd;
        v4 = g_gtos_cd_subrequest_state;
        if (v3 != 5) {
            g_gtos_cd_subrequest_state = 0;
            switch (v4) {
            case 1:
                if (v3 == 6) {
                    v3 = 7;
                } else {
                    v3 = 2;
                }
                break;
            case 2:
                if (v3 == 6) {
                    v3 = 8;
                } else {
                    v3 = 1;
                }
                break;
            }
        }
        switch (v3) {
        case 1:
            v3 = cd_read_finish();
            break;
        case 2:
            v3 = cd_read_seek_gtos();
            break;
        case 3:
            *(unsigned char *)cd_mode = 160;
            CdControlF(0xe, (int)cd_mode);
            v3 = 4;
            break;
        case 4:
            CdReadyCallback((int)cd_read_ready_cb_boot, v2);
            CdControlF(6, 0);
            v3 = 5;
            break;
        case 5:
            v3 = 6;
            break;
        case 7:
            v3 = cd_read_pause_reseek();
            break;
        case 8:
            v3 = cd_read_pause_stop();
            break;
        }
        cd_pending_cmd = v3;
    }
}

void cd_read_ready_cb_boot(unsigned char a0, int *a1)
{
    int buf[32];
    int status;
    int req;
    int pos;

    cd_last_intr = a0;
    status = *a1;
    req = g_gtos_cd_subrequest_state;
    g_gtos_cd_last_result_word = status;
    if (a0 != 1) {
        cd_read_on_error(a0, status);
        return;
    }
    switch (req) {
    case 1: cd_read_pause_reseek(); return;
    case 2: cd_read_pause_stop(); return;
    }
    CdGetSector(buf, 3);
    pos = g_gtos_cd_read_cur_lba;
    if (pos != CdPosToInt(buf)) {
        g_gtos_cd_drive_ready_state = 3;
        cd_read_pause_reseek();
        return;
    }
    pos++;
    g_gtos_cd_read_cur_lba = pos;
    if (g_gtos_cd_sector_callback() != 0) {
        cd_read_pause_stop();
    }
}

int cd_read_copy_sector(void)
{
    unsigned int rem = g_gtos_cd_read_rem_bytes;
    char *dst = g_gtos_cd_read_dst_ptr;
    unsigned int n = 2048;

    if (rem < 2048) {
        n = (rem + 3) & -4;
    }
    CdGetSector(dst, n >> 2);
    dst += n;
    rem -= n;
    g_gtos_cd_read_dst_ptr = dst;
    g_gtos_cd_read_rem_bytes = rem;
    return rem == 0;
}

int cd_is_read_state(int cmd_state)
{
    int v1;

    if (cmd_state == 0 || (unsigned char)((unsigned int)(cmd_state - 0x1) < 8) != 0) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    return v1;
}

void cd_read_begin_lba(int start_lba)
{
    if (disc_check_step() != 0) {
        g_gtos_cd_drive_ready_state = 4;
        return;
    }
    EnterCriticalSection();
    if (cd_is_read_state(cd_pending_cmd) != 0) {
        int state = 1;
        g_gtos_cd_read_cur_lba = start_lba;
        if (cd_pending_cmd == 0) {
            CdSyncCallback(cd_read_sync_cb_gtos);
            CdReadyCallback(0);
            cd_read_seek_gtos();
            state = 0;
        }
        g_gtos_cd_subrequest_state = state;
    } else {
        g_gtos_cd_drive_ready_state = 1;
    }
    ExitCriticalSection();
}
