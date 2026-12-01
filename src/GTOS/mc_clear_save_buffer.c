extern char g_gtos_mc_save_area[];
int crt_memset();

void mc_clear_save_buffer(void)
{
    crt_memset((int)g_gtos_mc_save_area, 0, 0x1f000);
}
