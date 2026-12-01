extern unsigned char g_gtos_cd_subrequest_state;
extern unsigned char cd_pending_cmd;
int disc_check_step(void);
int xa_get_status(int);
void xa_install_callbacks_jp(void);
void xa_apply_filter(void);
int xa_is_stream_state(int);
void EnterCriticalSection();
void ExitCriticalSection();

#if defined(VERSION_US)
void xa_install_callbacks_us(void);
#elif defined(VERSION_EU)
void xa_install_callbacks_eu(void);
#endif

void xa_stream_start(void)
{
    int state;

    if (disc_check_step() != 0) {
        return;
    }
    EnterCriticalSection();
    state = cd_pending_cmd;
    if (xa_is_stream_state(state) != 0) {
        int req;
        switch (state) {
        case 15:
        case 16:
            req = 0;
            break;
        case 0:
#if defined(VERSION_US)
            xa_install_callbacks_us();
#elif defined(VERSION_EU)
            xa_install_callbacks_eu();
#else
            xa_install_callbacks_jp();
#endif
            xa_apply_filter();
            req = 0;
            break;
        default:
            xa_get_status(1);
            req = 1;
            break;
        }
        g_gtos_cd_subrequest_state = req;
    }
    ExitCriticalSection();
}
