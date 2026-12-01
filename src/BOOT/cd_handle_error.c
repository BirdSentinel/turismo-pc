/* CD: answers a disc-error interrupt, idling the drive if the lid is open, else stopping it. */
extern unsigned char g_boot_cd_err_code;
int cd_set_idle(void);
int cd_pause_to_stop_boot(void);
int cd_reset_disc_state(void);

int cd_handle_error_boot(int intr, int status)
{
    int ret;

    if (intr == 5) {
        if ((status & 0x10) != 0) {
            g_boot_cd_err_code = 4;
            cd_reset_disc_state();
            ret = cd_set_idle();
        } else {
            g_boot_cd_err_code = 2;
            ret = cd_pause_to_stop_boot();
        }
    } else {
        ret = 5;
    }
    return ret;
}
