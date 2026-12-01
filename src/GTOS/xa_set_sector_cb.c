extern int g_gtos_cd_sector_callback_2;

int xa_set_sector_cb(int callback)
{
    int v1;

    v1 = g_gtos_cd_sector_callback_2;
    g_gtos_cd_sector_callback_2 = callback;
    return v1;
}
