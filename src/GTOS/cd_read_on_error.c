/* A CD read's interrupt other than completion: a disc error stops the read, finishing it when the shell is open. */
extern unsigned char g_gtos_cd_drive_ready_state;
int cd_read_finish();
int cd_read_pause_stop();
void disc_check_reset(void);

int cd_read_on_error(int intr, int status)
{
    int result;

    if (intr == 5) {
        if ((status & 0x10) != 0) {
            g_gtos_cd_drive_ready_state = 4;
            disc_check_reset();
            result = cd_read_finish();
        } else {
            g_gtos_cd_drive_ready_state = 2;
            result = cd_read_pause_stop();
        }
    } else {
        result = 5;
    }
    return result;
}
