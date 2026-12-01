extern char g_gtos_mc_save_area[];

void mc_disable_cancel(void)
{
    g_gtos_mc_save_area[0x1f065] = 0;
}
