#ifndef VERSION_US
extern int g_gtmenu_player_credits;

void credits_set(int credits)
{
    g_gtmenu_player_credits = credits;
}
asm("\t.globl\tset_player_credits_us\nset_player_credits_us = credits_set\n");
#endif
