extern int g_gtmenu_cd_error_state;
int cd_is_idle_gtmenu();
int cd_wait_read_done(void)
{
    do {
    } while (cd_is_idle_gtmenu() == 0);
    return *(unsigned char *)&g_gtmenu_cd_error_state;
}
