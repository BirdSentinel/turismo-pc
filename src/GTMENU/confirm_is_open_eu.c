/* Confirm dialog: whether it is open (European build). */
#ifdef VERSION_EU
extern int g_gtmenu_eu_confirm_open_flag;
int confirm_is_open(void)
{
    return g_gtmenu_eu_confirm_open_flag;
}
#endif
