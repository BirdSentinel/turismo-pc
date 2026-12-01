extern unsigned char cd_last_intr;
extern int g_gtmain_cd_last_status;
int cd_reset_disc_state();

int cd_default_sync_cb(int intr_status, int cd_result)
{
    
    

    cd_last_intr = intr_status;
    cd_result = *(int *)cd_result;
    g_gtmain_cd_last_status = cd_result;
    cd_result = cd_result & 0x10;
    if (cd_result != 0) {
        cd_result = cd_reset_disc_state();
    }
    return cd_result;
}
