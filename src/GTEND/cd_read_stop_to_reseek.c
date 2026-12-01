extern int g_gtend_cd_cmd_state;
void cd_read_pause();
int cd_read_stop_to_reseek(void)
{
    cd_read_pause();
    *(char *)&g_gtend_cd_cmd_state = 2;
    return 2;
}
