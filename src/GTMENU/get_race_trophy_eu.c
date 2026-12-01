#ifdef VERSION_EU
extern int g_gtmenu_eu_cup_results;

int get_race_trophy_eu(int race_index)
{
    return *(unsigned char *)((int)&g_gtmenu_eu_cup_results + race_index);
}
asm("\t.globl\tget_race_trophy_us\nget_race_trophy_us = get_race_trophy_eu\n");
#endif
