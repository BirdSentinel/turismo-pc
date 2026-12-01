extern unsigned char g_gtos_cd_subrequest_state;
extern unsigned char cd_pending_cmd;
extern int k_gtmain_footer_choice_right_rect;
extern int k_gtmain_footer_backdrop_rect;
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
#else
#endif

void cd_stream_restart(void)
{
    int state;

    if (disc_check_step() != 0) {
        return;
    }
    EnterCriticalSection();
    state = cd_pending_cmd;
    k_gtmain_footer_choice_right_rect = k_gtmain_footer_backdrop_rect;
    if (xa_is_stream_state(state) != 0) {
        int req;
        if (state == 0) {
#if defined(VERSION_US)
            xa_install_callbacks_us();
#elif defined(VERSION_EU)
            xa_install_callbacks_eu();
#else
            xa_install_callbacks_jp();
#endif
            xa_apply_filter();
            req = 0;
        } else {
            xa_get_status(1);
            req = 1;
        }
        g_gtos_cd_subrequest_state = req;
    }
    ExitCriticalSection();
}
