extern int g_gtmenu_car_logo_active_idx;
extern char g_gtmenu_jp_loaded_logo_name[];
int crt_memset();

void car_logo_reset(void)
{
    crt_memset((int)g_gtmenu_jp_loaded_logo_name, 0, 8);
    g_gtmenu_car_logo_active_idx = -1;
}
