extern unsigned char g_gtend_cd_pending_req;
extern unsigned char g_gtend_cd_cmd_state;
extern int g_gtend_xa_current_lba;
extern int g_gtend_xa_start_lba;
int cd_probe_poll(void);
int xa_poll_state(int);
void xa_install_callbacks(void);
int xa_start_filter(void);
int xa_can_start(int);
void EnterCriticalSection(void);
void ExitCriticalSection(void);

void xa_play(void)
{
    int state;

    if (cd_probe_poll() != 0) {
        return;
    }
    EnterCriticalSection();
    state = g_gtend_cd_cmd_state;
    g_gtend_xa_current_lba = g_gtend_xa_start_lba;
    if (xa_can_start(state) != 0) {
        int req;
        if (state == 0) {
            xa_install_callbacks();
            xa_start_filter();
            req = 0;
        } else {
            xa_poll_state(1);
            req = 1;
        }
        g_gtend_cd_pending_req = req;
    }
    ExitCriticalSection();
}
