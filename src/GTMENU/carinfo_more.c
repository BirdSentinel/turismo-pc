#if defined(VERSION_US) || defined(VERSION_EU)
/* Car-info screen: whether MORE has nothing to show (no more-info page, not on a maker's special page). */
#ifdef VERSION_US
extern int g_gtmenu_eu_active_event_handler;
#else
extern unsigned short g_gtmenu_eu_cur_page_id;
#endif
int car_has_more_info(const char *name);

int carinfo_more_unavailable(const char *name)
{
#ifdef VERSION_US
    unsigned short page = *(unsigned short *)&g_gtmenu_eu_active_event_handler;
#else
    unsigned short page = g_gtmenu_eu_cur_page_id;
#endif
    int result = 0;

    if (!car_has_more_info(name)) {
        if (page != 50 && page != 54 && page != 62 && page != 70 && page != 58)
            result = page != 66;
    }
    return result;
}
#endif
