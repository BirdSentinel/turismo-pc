int quick_menu_challenge();

#if defined(VERSION_US) || defined(VERSION_EU)
#ifdef VERSION_US
extern char g_gtmain_str_challenge_max_speed_or_eu_rpm[];
#else
extern char g_gtmain_eu_str_challenge_max_speed[];
#endif
#else
extern char g_gtmain_max_speed_challenge_str[];
extern char k_gtmain_str_max_speed_records[];
#endif

int max_speed_menu(int can_replay)
{
#if defined(VERSION_US) || defined(VERSION_EU)
#ifdef VERSION_US
    return quick_menu_challenge(can_replay, 2, (int)g_gtmain_str_challenge_max_speed_or_eu_rpm, (int)(g_gtmain_str_challenge_max_speed_or_eu_rpm + 70));
#else
    return quick_menu_challenge(can_replay, 2, (int)g_gtmain_eu_str_challenge_max_speed, (int)(g_gtmain_eu_str_challenge_max_speed + 70));
#endif
#else
    return quick_menu_challenge(can_replay, 2, (int)g_gtmain_max_speed_challenge_str, (int)k_gtmain_str_max_speed_records);
#endif
}
