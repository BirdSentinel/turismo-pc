extern int cd_pending_cmd;
void xa_mute_and_pause();

int xa_pause_stop(void)
{
    xa_mute_and_pause();
    *(char *)&cd_pending_cmd = 9;
    return 9;
}
