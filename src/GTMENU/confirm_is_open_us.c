/* Confirm dialog: whether it is open (North American build). */
#ifdef VERSION_US
extern int g_gtmenu_eu_logo_idx_us_confirm;
int confirm_is_open(void)
{
    return g_gtmenu_eu_logo_idx_us_confirm;
}
#endif
