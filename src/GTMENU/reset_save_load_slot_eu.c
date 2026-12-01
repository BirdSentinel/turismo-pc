#ifdef VERSION_EU
extern char g_gtmenu_eu_default_pulse_state[];
int crt_memset();

void pulse_box_reset_eu(void)
{
    crt_memset((int)g_gtmenu_eu_default_pulse_state, 0, 4);
}
#endif
