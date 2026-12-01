extern int g_gtmenu_cd_active_op;
int cd_is_idle_gtmenu(void)
{
    return (unsigned char)(*(unsigned char *)&g_gtmenu_cd_active_op == 0);
}
