extern int g_gtmain_cd_active_cmd_state;
void cd_read_pause();
int cd_read_retry_async(void)
{
    cd_read_pause();
    *(char *)&g_gtmain_cd_active_cmd_state = 2;
    return 2;
}
