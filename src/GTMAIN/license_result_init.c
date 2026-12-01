/* Sets up the licence test result screen: resets its timer and image, starts its spinning object,
   and picks the title and menu track by the result kind. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_800929F4[];
extern char g_jp_str_80092A08[];
extern char g_jp_str_80092A20[];
extern char g_jp_str_80092A38[];
#endif
extern char g_gtmain_quick_menu_state[];
void menu_bgm_play();
void pad_info_act_gtos_alias();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#endif

int license_result_init(void)
{
    int state;
    int kind;
    int track;

    state = (int)(char *)&g_gtmain_quick_menu_state;
    *(short *)((char *)&g_gtmain_quick_menu_state + 38) = 0;
    *(char *)((char *)&g_gtmain_quick_menu_state + 9) = 0;
    pad_info_act_gtos_alias((int)((char *)&g_gtmain_quick_menu_state + 60));
    kind = *(char *)((char *)&g_gtmain_quick_menu_state + 4);
    switch (kind) {
    case 1:
#if defined(VERSION_US) || defined(VERSION_EU)
        *(int *)state = (int)(g_gtmain_loc_string_block + 0x8e3);
        track = 0x13;
#else
        *(int *)state = (int)g_jp_str_80092A20;
        track = 0x15;
#endif
        break;
    case 2:
#if defined(VERSION_US) || defined(VERSION_EU)
        *(int *)state = (int)(g_gtmain_loc_string_block + 0x8c9);
        track = 0x13;
#else
        *(int *)state = (int)g_jp_str_80092A08;
        track = 0x14;
#endif
        break;
    case 3:
#if defined(VERSION_US) || defined(VERSION_EU)
        *(int *)state = (int)(g_gtmain_loc_string_block + 0x8b1);
#else
        *(int *)state = (int)g_jp_str_800929F4;
#endif
        track = 0x13;
        break;
    default:
#if defined(VERSION_US) || defined(VERSION_EU)
        *(int *)state = (int)(g_gtmain_loc_string_block + 0x8fe);
#else
        *(int *)state = (int)g_jp_str_80092A38;
#endif
        track = 0x10;
        break;
    }
    menu_bgm_play(track);
    return 0;
}
