#ifdef VERSION_US
extern char g_gtmenu_us_default_pulse_state[];
int crt_memset();

void pulse_box_reset_us(void)
{
    crt_memset((int)g_gtmenu_us_default_pulse_state, 0, 4);
}
#endif
