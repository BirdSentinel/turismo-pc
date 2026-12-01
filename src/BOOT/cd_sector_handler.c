extern int g_boot_cd_sector_cb;
int cd_read_sector_default_boot();

int cd_set_sector_handler(int handler)
{
    int v1;
    int v2;

    v1 = g_boot_cd_sector_cb;
    if (handler == 0) {
        v2 = (int)cd_read_sector_default_boot;
    } else {
        v2 = handler;
    }
    g_boot_cd_sector_cb = v2;
    return v1;
}
