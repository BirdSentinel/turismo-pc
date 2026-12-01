/* CD sync callback while idle: keeps the interrupt and result, and resets
   the disc state when the result shows the shell open. */
extern unsigned char g_boot_cd_intr_status;
extern int g_boot_cd_result;
int cd_reset_disc_state();

int cd_idle_sync_cb(unsigned char intr, int *result)
{
    int status;

    g_boot_cd_intr_status = intr;
    status = *result;
    g_boot_cd_result = status;
    status &= 0x10;
    if (status != 0) {
        status = cd_reset_disc_state();
    }
    return status;
}
