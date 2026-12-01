extern unsigned char g_gtend_cd_pending_req;
extern unsigned char g_gtend_cd_cmd_state;
int cd_probe_poll(void);
int xa_poll_state(int);
void xa_install_callbacks(void);
int xa_start_filter(void);
int xa_can_start(int);
void EnterCriticalSection(void);
void ExitCriticalSection(void);

static void xa_resume(void)
{
    int state;

    if (cd_probe_poll() != 0) {
        return;
    }
    EnterCriticalSection();
    state = g_gtend_cd_cmd_state;
    if (xa_can_start(state) != 0) {
        int req;
        switch (state) {
        case 15:
        case 16:
            req = 0;
            break;
        case 0:
            xa_install_callbacks();
            xa_start_filter();
            req = 0;
            break;
        default:
            xa_poll_state(1);
            req = 1;
            break;
        }
        g_gtend_cd_pending_req = req;
    }
    ExitCriticalSection();
}
