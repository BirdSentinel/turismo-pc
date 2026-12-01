/* Japan's cup results: the result byte recorded for a cup. */
extern unsigned char g_gtmenu_cup_results[];

int get_race_trophy(int cup)
{
    return g_gtmenu_cup_results[cup];
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tget_race_trophy_us\nget_race_trophy_us = get_race_trophy\n");
#endif
