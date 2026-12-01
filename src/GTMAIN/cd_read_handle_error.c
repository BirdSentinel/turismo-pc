extern int g_gtmain_cd_status_code;
int cd_read_finish();
int cd_read_stop_async();
int cd_reset_disc_state();
int cd_read_handle_error(int intr_status, int cd_status)
{
    int v1;

    if (intr_status == 5) {
        if ((cd_status & 0x10) != 0) {
            *(char *)&g_gtmain_cd_status_code = 4;
            cd_reset_disc_state();
            v1 = cd_read_finish();
        } else {
            *(char *)&g_gtmain_cd_status_code = 2;
            v1 = cd_read_stop_async();
        }
    } else {
        v1 = 5;
    }
    return v1;
}
