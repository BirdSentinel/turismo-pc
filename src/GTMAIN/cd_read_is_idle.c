extern int g_gtmain_cd_active_cmd_state;
int cd_read_is_idle(void)
{
    return (unsigned char)(*(unsigned char *)&g_gtmain_cd_active_cmd_state == 0);
}
