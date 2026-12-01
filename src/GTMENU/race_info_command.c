#if !defined(VERSION_US) && !defined(VERSION_EU)
const char k_gtmenu_race_info_rank_6th[8] = "6th.";
const char k_gtmenu_race_info_rank_5th[8] = "5th.";
const char k_gtmenu_race_info_rank_4th[8] = "4th.";
const char k_gtmenu_race_info_rank_3rd[8] = "3rd.";
const char k_gtmenu_race_info_rank_2nd[8] = "2nd.";
const char k_gtmenu_race_info_rank_1st[8] = "1st.";
const char k_gtmenu_race_info_rank_pole[8] = "P.P.";
#endif

extern int g_gtmenu_hovered_link_cmd;
int menu_play_sfx_gtmenu();
int dispatch_menu_command();
int race_info_close();
void race_info_restore_handler();
int strcmp();

int race_info_command(void)
{
    int v1;
    int v2;

    v1 = g_gtmenu_hovered_link_cmd;
    v2 = 0;
    if (strcmp(v1, (int)"CARSPEC_BACK") == 0) {
        menu_play_sfx_gtmenu(5);
        v2 = 1;
        race_info_close();
    } else if (dispatch_menu_command() != 0) {
        v2 = 1;
        race_info_restore_handler();
    } else {
        menu_play_sfx_gtmenu(6);
    }
    return v2;
}
