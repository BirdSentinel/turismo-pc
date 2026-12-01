extern int g_gtmain_cd_status_code;
int cd_read_is_idle();
int cd_read_wait(void)
{
    do {
    } while (cd_read_is_idle() == 0);
    return *(unsigned char *)&g_gtmain_cd_status_code;
}
