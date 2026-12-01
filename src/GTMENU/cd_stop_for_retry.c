extern int g_gtmenu_cd_active_op;
void cd_pause_stream();
int cd_stop_for_retry(void)
{
    cd_pause_stream();
    *(char *)&g_gtmenu_cd_active_op = 2;
    return 2;
}
