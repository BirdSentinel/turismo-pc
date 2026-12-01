extern int g_gtos_option_xa_active;
int xa_poll_status();
int xa_play_if_ready();

void shell_xa_poll(void)
{
    int v1;

    v1 = *(char *)&g_gtos_option_xa_active;
    if (v1 == 1) {
        if (xa_poll_status() == 0) {
            xa_play_if_ready();
        }
    }
}
