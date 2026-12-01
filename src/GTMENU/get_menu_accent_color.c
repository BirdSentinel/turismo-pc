#ifdef VERSION_EU
/* Car-info screen: whether it is showing. */
#include "carinfo.h"

int carinfo_is_active(void)
{
    return carinfo_active;
}
#elif !defined(VERSION_US)
extern int g_gtmenu_pad1_input_enabled;
int get_menu_accent_color(void)
{
    int v1;

    v1 = *(char *)&g_gtmenu_pad1_input_enabled;
    return v1;
}
#endif
