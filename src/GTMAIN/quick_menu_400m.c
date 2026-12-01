#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092B40[];
extern char g_jp_str_80092B7C[];
#endif
int quick_menu_challenge();

#ifdef VERSION_US
extern char g_gtmain_us_str_challenge_400m[];

int quick_menu_400m(int can_replay)
{
    return quick_menu_challenge(can_replay, 0, (int)g_gtmain_us_str_challenge_400m, (int)(g_gtmain_us_str_challenge_400m + 66));
}
#elif defined(VERSION_EU)
extern char g_gtmain_eu_str_challenge_400m[];

int quick_menu_400m(int can_replay)
{
    return quick_menu_challenge(can_replay, 0, (int)g_gtmain_eu_str_challenge_400m, (int)(g_gtmain_eu_str_challenge_400m + 66));
}
#else
int quick_menu_400m(int can_replay)
{
    return quick_menu_challenge(can_replay, 0, (int)g_jp_str_80092B40, (int)g_jp_str_80092B7C);
}
#endif
