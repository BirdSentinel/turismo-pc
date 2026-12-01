/* Sets up the licence-acquired screen: resets its timer, shows its image, starts its spinning
   object a quarter turn on and switches to menu track 15. */
extern char g_gtmain_quick_menu_state[];
void menu_bgm_play();
void menu_bgm_stop();
void pad_info_act_gtos_alias();

int license_acquired_init(void)
{
    short state; /* kept: the plain form compiles differently; cause not established */

    state = (int)g_gtmain_quick_menu_state;
    *(short *)(g_gtmain_quick_menu_state + 40) = 0;
    *(char *)(g_gtmain_quick_menu_state + 9) = 1;
    pad_info_act_gtos_alias((int)(g_gtmain_quick_menu_state + 60));
    *(short *)(g_gtmain_quick_menu_state + 60) += 0x400;
    menu_bgm_stop();
    menu_bgm_play(0xf);
    return 0;
}
