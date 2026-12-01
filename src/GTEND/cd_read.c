extern unsigned char cd_intr;
extern unsigned char g_gtend_cd_pending_req;
extern unsigned char g_gtend_cd_error_code;
extern unsigned char g_gtend_cd_cmd_state;
extern unsigned char g_gtend_cd_mode_param[];
extern int (*g_gtend_cd_sector_callback)(void);
extern int g_gtend_cd_last_result;
extern unsigned int g_gtend_cd_read_remain;
extern int g_gtend_cd_read_lba;
extern char *g_gtend_cd_read_dst_ptr;
int cd_probe_poll(void);
int cd_read_finish_idle();
int cd_read_disk_error();
int cd_read_seek();
int cd_read_stop_to_idle();
int cd_read_stop_to_reseek();
static void cd_read_ready_callback(unsigned char, int *);
void CdSyncCallback();
void CdReadyCallback();
void CdControlF();
void CdGetSector();
int CdPosToInt();
void EnterCriticalSection(void);
void ExitCriticalSection(void);

static void cd_read_sync_callback(unsigned char intr, int *result)
{
    int state;
    int req;
    int status;

    cd_intr = intr;
    status = *result;
    g_gtend_cd_last_result = status;
    if (intr != 2) {
        cd_read_disk_error(intr, status);
        return;
    }
    state = g_gtend_cd_cmd_state;
    req = g_gtend_cd_pending_req;
    if (state != 5) {
        g_gtend_cd_pending_req = 0;
        switch (req) {
        case 1:
            if (state == 6) {
                state = 7;
            } else {
                state = 2;
            }
            break;
        case 2:
            if (state == 6) {
                state = 8;
            } else {
                state = 1;
            }
            break;
        }
    }
    switch (state) {
    case 1: state = cd_read_finish_idle(); break;
    case 2: state = cd_read_seek(); break;
    case 3:
        g_gtend_cd_mode_param[0] = 0xa0;
        CdControlF(0xe, g_gtend_cd_mode_param);
        state = 4;
        break;
    case 4:
        CdReadyCallback(cd_read_ready_callback);
        CdControlF(6, 0);
        state = 5;
        break;
    case 5: state = 6; break;
    case 7: state = cd_read_stop_to_reseek(); break;
    case 8: state = cd_read_stop_to_idle(); break;
    }
    g_gtend_cd_cmd_state = state;
}

static void cd_read_ready_callback(unsigned char a0, int *a1)
{
    int buf[32];
    int status;
    int req;
    int pos;

    cd_intr = a0;
    status = *a1;
    req = g_gtend_cd_pending_req;
    g_gtend_cd_last_result = status;
    if (a0 != 1) {
        cd_read_disk_error(a0, status);
        return;
    }
    switch (req) {
    case 1: cd_read_stop_to_reseek(); return;
    case 2: cd_read_stop_to_idle(); return;
    }
    CdGetSector(buf, 3);
    pos = g_gtend_cd_read_lba;
    if (pos != CdPosToInt(buf)) {
        g_gtend_cd_error_code = 3;
        cd_read_stop_to_reseek();
        return;
    }
    pos++;
    g_gtend_cd_read_lba = pos;
    if (g_gtend_cd_sector_callback() != 0) {
        cd_read_stop_to_idle();
    }
}

int cd_read_default_sector_cb(void)
{
    unsigned int rem = g_gtend_cd_read_remain;
    char *dst = g_gtend_cd_read_dst_ptr;
    unsigned int n = 2048;

    if (rem < 2048) {
        n = (rem + 3) & -4;
    }
    CdGetSector(dst, n >> 2);
    dst += n;
    rem -= n;
    g_gtend_cd_read_dst_ptr = dst;
    g_gtend_cd_read_remain = rem;
    return rem == 0;
}

int cd_read_can_start(int cmd_state)
{
    int v1;

    if (cmd_state == 0 || (unsigned char)((unsigned int)(cmd_state - 0x1) < 8) != 0) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    return v1;
}

void cd_read_start(int lba)
{
    if (cd_probe_poll() != 0) {
        g_gtend_cd_error_code = 4;
        return;
    }
    EnterCriticalSection();
    if (cd_read_can_start(g_gtend_cd_cmd_state) != 0) {
        int req = 1;
        g_gtend_cd_read_lba = lba;
        if (g_gtend_cd_cmd_state == 0) {
            CdSyncCallback(cd_read_sync_callback);
            CdReadyCallback(0);
            cd_read_seek();
            req = 0;
        }
        g_gtend_cd_pending_req = req;
    } else {
        g_gtend_cd_error_code = 1;
    }
    ExitCriticalSection();
}
