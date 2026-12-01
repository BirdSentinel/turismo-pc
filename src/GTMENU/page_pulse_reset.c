extern char g_gtmenu_jp_pulse_init_state[];
int crt_memset();

void page_pulse_reset(void)
{
    crt_memset((int)g_gtmenu_jp_pulse_init_state, 0, 4);
}
