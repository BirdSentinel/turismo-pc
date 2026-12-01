/* The CD sync callback of an idle drive: keeps the interrupt and status, and restarts the disc check when the shell is open. */
extern unsigned char g_gtos_cd_last_intr_alias;
extern int g_gtos_eu_cd_last_status;
int disc_check_reset();

void cd_idle_sync_cb(unsigned char intr, int *result)
{
    int status;

    g_gtos_cd_last_intr_alias = intr;
    status = *result;
    g_gtos_eu_cd_last_status = status;
    if ((status & 0x10) != 0) {
        disc_check_reset();
    }
}
