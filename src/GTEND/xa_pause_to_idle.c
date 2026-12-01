extern int g_gtend_cd_cmd_state;
void xa_mute_and_pause();

int xa_pause_to_idle(void)
{
    xa_mute_and_pause();
    *(char *)&g_gtend_cd_cmd_state = 9;
    return 9;
}
