extern int g_gtmain_cd_ready_handler;
int cd_copy_sector_cb();

int cd_set_sector_cb(int callback)
{
    int v1;
    int v2;

    v1 = g_gtmain_cd_ready_handler;
    if (callback == 0) {
        v2 = (int)cd_copy_sector_cb;
    } else {
        v2 = callback;
    }
    g_gtmain_cd_ready_handler = v2;
    return v1;
}
asm("\t.globl\tcd_set_sector_cb_gtos\ncd_set_sector_cb_gtos = cd_set_sector_cb\n");
