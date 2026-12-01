#if defined(VERSION_US) || defined(VERSION_EU)
void play_sfx_pan_west(int, int, int, int);
#else
void play_sfx_pan(int, int, int, int);
#endif

void menu_play_sfx_gtmain(int sfx_id)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    play_sfx_pan_west(sfx_id, 0x4000, 0x40, 0);
#else
    play_sfx_pan(sfx_id, 0x4000, 0x40, 0);
#endif
}
asm("\t.globl\tmenu_play_sfx\nmenu_play_sfx = menu_play_sfx_gtmain\n");
