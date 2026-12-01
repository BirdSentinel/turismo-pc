extern int (*g_gtos_cd_sector_callback)(void);
int cd_read_copy_sector(void);

int cd_set_sector_cb_gtos(int callback)
{
    int (*v1)(void);
    int (*v2)(void);

    v1 = g_gtos_cd_sector_callback;
    if (callback == 0) {
        v2 = cd_read_copy_sector;
    } else {
        v2 = (int (*)(void))callback;
    }
    g_gtos_cd_sector_callback = v2;
    return (int)v1;
}
