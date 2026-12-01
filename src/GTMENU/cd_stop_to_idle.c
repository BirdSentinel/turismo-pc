extern int g_gtmenu_cd_active_op;
void cd_pause_stream();
int cd_stop_to_idle(void)
{
    cd_pause_stream();
    *(char *)&g_gtmenu_cd_active_op = 1;
    return 1;
}
