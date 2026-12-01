extern unsigned char cd_last_intr;
extern unsigned char g_gtmain_xa_pending_request;
extern unsigned char g_gtmain_cd_status_code;
extern unsigned char g_gtmain_cd_active_cmd_state;
extern unsigned char cd_mode[];
int cd_copy_sector_cb(void);
extern int (*g_gtmain_cd_ready_handler)(void);
extern int g_gtmain_cd_last_status;
extern unsigned int g_gtmain_cd_read_rem_bytes;
extern int g_gtmain_cd_read_lba;
extern char *g_gtmain_cd_read_dst_ptr;
int cd_poll_disc_ready();
int cd_read_finish();
int cd_read_handle_error();
int cd_read_seek_gtmain();
int cd_read_stop_async();
int cd_read_retry_async();
static void cd_read_ready_cb_gtmain(unsigned char arg0, int *arg1);
int CdSyncCallback();
int CdReadyCallback();
int CdControlF();
void EnterCriticalSection(void);
void ExitCriticalSection(void);

static void cd_read_sync_cb_gtmain(unsigned char intr, int *result)
{
    int res;
    int state;
    int cmd;

    cd_last_intr = intr;
    res = *result;
    g_gtmain_cd_last_status = res;
    if (intr != 2) {
        cd_read_handle_error(intr, res);
        return;
    }
    state = g_gtmain_cd_active_cmd_state;
    cmd = g_gtmain_xa_pending_request;
    if (state != 5) {
        g_gtmain_xa_pending_request = 0;
        switch (cmd) {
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
    case 1:
        state = cd_read_finish();
        break;
    case 2:
        state = cd_read_seek_gtmain();
        break;
    case 3:
        cd_mode[0] = 0xa0;
        CdControlF(0xe, (int)cd_mode);
        state = 4;
        break;
    case 4:
        CdReadyCallback((int)cd_read_ready_cb_gtmain);
        CdControlF(6, 0);
        state = 5;
        break;
    case 5:
        state = 6;
        break;
    case 7:
        state = cd_read_retry_async();
        break;
    case 8:
        state = cd_read_stop_async();
        break;
    }
    g_gtmain_cd_active_cmd_state = state;
}

int cd_read_handle_error();
void CdGetSector();
int CdPosToInt();

static void cd_read_ready_cb_gtmain(unsigned char a0, int *a1)
{
    int buf[32];
    int status;
    int req;
    int pos;

    cd_last_intr = a0;
    status = *a1;
    req = g_gtmain_xa_pending_request;
    g_gtmain_cd_last_status = status;
    if (a0 != 1) {
        cd_read_handle_error(a0, status);
        return;
    }
    switch (req) {
    case 1: cd_read_retry_async(); return;
    case 2: cd_read_stop_async(); return;
    }
    CdGetSector(buf, 3);
    pos = g_gtmain_cd_read_lba;
    if (pos != CdPosToInt(buf)) {
        g_gtmain_cd_status_code = 3;
        cd_read_retry_async();
        return;
    }
    pos++;
    g_gtmain_cd_read_lba = pos;
    if (g_gtmain_cd_ready_handler() != 0) {
        cd_read_stop_async();
    }
}



int cd_copy_sector_cb(void)
{
    unsigned int rem = g_gtmain_cd_read_rem_bytes;
    char *dst = g_gtmain_cd_read_dst_ptr;
    unsigned int chunk = 2048;

    if (rem < 2048) {
        chunk = (rem + 3) & ~3;
    }
    CdGetSector(dst, chunk >> 2);
    dst += chunk;
    rem -= chunk;
    g_gtmain_cd_read_dst_ptr = dst;
    g_gtmain_cd_read_rem_bytes = rem;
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

void cd_read_from_sector(int lba)
{
    if (cd_poll_disc_ready() != 0) {
        g_gtmain_cd_status_code = 4;
        return;
    }
    EnterCriticalSection();
    if (cd_is_read_state(g_gtmain_cd_active_cmd_state) != 0) {
        int state = 1;
        g_gtmain_cd_read_lba = lba;
        if (g_gtmain_cd_active_cmd_state == 0) {
            CdSyncCallback((int)cd_read_sync_cb_gtmain);
            CdReadyCallback(0);
            cd_read_seek_gtmain();
            state = 0;
        }
        g_gtmain_xa_pending_request = state;
    } else {
        g_gtmain_cd_status_code = 1;
    }
    ExitCriticalSection();
}
asm("\t.globl\tcd_read_begin_lba\ncd_read_begin_lba = cd_read_from_sector\n");
