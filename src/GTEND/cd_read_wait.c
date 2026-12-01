extern int g_gtend_cd_error_code;
int cd_is_idle();

int cd_read_wait(void)
{
    do {
    } while (cd_is_idle() == 0);
    return *(unsigned char *)&g_gtend_cd_error_code;
}
