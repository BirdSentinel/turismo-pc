extern char g_gtmenu_default_pulse_state[];
int crt_memset();

void pulse_box_reset(void)
{
    crt_memset((int)g_gtmenu_default_pulse_state, 0, 4);
}
