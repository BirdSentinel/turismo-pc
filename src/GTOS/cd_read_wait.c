extern int g_gtos_cd_drive_ready_state;
int cd_is_idle();

int cd_read_wait(void)
{
    do {
    } while (cd_is_idle() == 0);
    return *(unsigned char *)&g_gtos_cd_drive_ready_state;
}
