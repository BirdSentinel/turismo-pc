#ifndef VERSION_US
extern int g_gtmenu_player_credits;

int credits_get(void)
{
    return g_gtmenu_player_credits;
}
asm("\t.globl\tget_player_credits_us\nget_player_credits_us = credits_get\n");
#endif
