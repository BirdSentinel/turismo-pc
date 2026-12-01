extern int g_boot_cd_io_state;

int cd_is_idle(void)
{
    return (unsigned char)(*(unsigned char *)&g_boot_cd_io_state == 0);
}
