extern int g_gtend_cd_sector_callback;
int cd_read_default_sector_cb();

int cd_read_set_sector_cb(int callback)
{
    int v1;
    int v2;

    v1 = g_gtend_cd_sector_callback;
    if (callback == 0) {
        v2 = (int)cd_read_default_sector_cb;
    } else {
        v2 = callback;
    }
    g_gtend_cd_sector_callback = v2;
    return v1;
}
