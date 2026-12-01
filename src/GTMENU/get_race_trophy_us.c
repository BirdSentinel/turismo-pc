#ifdef VERSION_US
extern int g_gtmenu_us_cup_results;

int get_race_trophy_us(int race_idx)
{
    return *(unsigned char *)((int)&g_gtmenu_us_cup_results + race_idx);
}
#endif
