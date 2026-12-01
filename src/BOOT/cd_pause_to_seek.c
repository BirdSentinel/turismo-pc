extern int g_boot_cd_io_state;
void cd_pause();

int cd_pause_to_seek_boot(void)
{
    cd_pause();
    *(char *)&g_boot_cd_io_state = 2;
    return 2;
}
