#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092B54[];
extern char g_jp_str_80092B8C[];
#endif
int quick_menu_challenge();

#ifdef VERSION_US
extern char g_gtmain_us_str_challenge_1000m[];

int quick_menu_1000m(int can_replay)
{
    return quick_menu_challenge(can_replay, 1, (int)g_gtmain_us_str_challenge_1000m, (int)(g_gtmain_us_str_challenge_1000m + 68));
}
#else
#ifdef VERSION_EU
extern char g_gtmain_eu_str_challenge_1000m[];

int quick_menu_1000m(int can_replay)
{
    return quick_menu_challenge(can_replay, 1, (int)g_gtmain_eu_str_challenge_1000m, (int)(g_gtmain_eu_str_challenge_1000m + 68));
}
#else
int quick_menu_1000m(int can_replay)
{
    return quick_menu_challenge(can_replay, 1, (int)g_jp_str_80092B54, (int)g_jp_str_80092B8C);
}
#endif
#endif
