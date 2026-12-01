extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
int game_day_advance();
void bgm_switch();
int load_menu_page();

#if defined(VERSION_US) || defined(VERSION_EU)
#define bgm_switch bgm_change_west
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
void page_set_hifi_locked(int);
#ifdef VERSION_US
int get_race_trophy_us(int);
#define CHECK_SPECIAL2_23BF4 get_race_trophy_us
#else
int get_race_trophy_eu(int);
#define CHECK_SPECIAL2_23BF4 get_race_trophy_eu
#endif
#define MENU_BGM_23BF4 3
#else
#define MENU_BGM_23BF4 2
#endif

void open_menu_entry_page(int entry_mode)
{
    int v1;
    unsigned short v2;
    int v3;
    unsigned short v4;
    unsigned short v5;
    unsigned short v6;
    unsigned short v7;
    unsigned short v8;
    unsigned short v9;
    unsigned short v10;
    unsigned short v11;
    unsigned short v12;
    unsigned short v13;
    unsigned short v14;

    switch (entry_mode) {
    case 8:
        v2 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 9;
        *(short *)&g_gtmenu_prev_page_id = v2;
        bgm_switch(MENU_BGM_23BF4);
        v3 = (int)"LICENSE-B.HTM";
        break;
    case 9:
        v4 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 0xa;
        *(short *)&g_gtmenu_prev_page_id = v4;
        bgm_switch(MENU_BGM_23BF4);
        v3 = (int)"LICENSE-A.HTM";
        break;
    case 0xa:
        v5 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 0xb;
        *(short *)&g_gtmenu_prev_page_id = v5;
        bgm_switch(MENU_BGM_23BF4);
        v3 = (int)"LICENSE-IA.HTM";
        break;
    case 7:
        v6 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 0xd;
        *(short *)&g_gtmenu_prev_page_id = v6;
        bgm_switch(MENU_BGM_23BF4);
        v3 = (int)"GTF-GT.HTM";
        break;
    case 0xc:
        v7 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 0x2c;
        *(short *)&g_gtmenu_prev_page_id = v7;
        bgm_switch(MENU_BGM_23BF4);
        game_day_advance(1);
        v3 = (int)"GTF-TT.HTM";
        break;
    case 0xd:
        v8 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 0x12;
        *(short *)&g_gtmenu_prev_page_id = v8;
        bgm_switch(MENU_BGM_23BF4);
        v3 = (int)"GTF-SPECIAL.HTM";
        break;
#if defined(VERSION_US) || defined(VERSION_EU)
    case 0x11: {
        unsigned short prev = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 0x13;
        *(short *)&g_gtmenu_prev_page_id = prev;
        bgm_switch(MENU_BGM_23BF4);
        page_set_hifi_locked(1);
        if (CHECK_SPECIAL2_23BF4(3) == 1) {
            page_set_hifi_locked(0);
        }
        v3 = (int)"GTF-SPECIAL2.HTM";
        break;
    }
    case 0x12: {
        unsigned short prev = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 0x27;
        *(short *)&g_gtmenu_prev_page_id = prev;
        bgm_switch(MENU_BGM_23BF4);
        v3 = (int)"GTF-HIFI.HTM";
        break;
    }
#endif
    case 0x10:
        v9 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 0x28;
        *(short *)&g_gtmenu_prev_page_id = v9;
        bgm_switch(MENU_BGM_23BF4);
        v3 = (int)"TEST.HTM";
        break;
    case 0xe:
        v10 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 0x21;
        *(short *)&g_gtmenu_prev_page_id = v10;
        bgm_switch(MENU_BGM_23BF4);
        v3 = (int)"GTF-SPOT.HTM";
        break;
    case 4:
        v11 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 1;
        *(short *)&g_gtmenu_prev_page_id = v11;
        bgm_switch(1);
        v3 = (int)"map.htm";
        break;
    case 5:
        v12 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 0xc;
        *(short *)&g_gtmenu_prev_page_id = v12;
        bgm_switch(MENU_BGM_23BF4);
        v3 = (int)"GTF.HTM";
        break;
    case 3:
        v13 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 3;
        *(short *)&g_gtmenu_prev_page_id = v13;
        bgm_switch(0);
        v3 = (int)"loadsave.htm";
        break;
    default:
        v3 = (int)"title.htm";
        v14 = *(unsigned short *)&g_gtmenu_cur_page_id;
        *(short *)&g_gtmenu_cur_page_id = 0x28f;
        *(short *)&g_gtmenu_prev_page_id = v14;
        break;
    }
    load_menu_page(v3);
}
