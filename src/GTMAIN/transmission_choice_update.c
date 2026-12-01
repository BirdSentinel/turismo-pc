extern short g_gtmain_footer_choice_index;
extern int g_gtmain_prestart_gear_select;
extern short start_countdown_seconds;
int set_player_transmission();
int choice_box_update_input();
int play_race_sfx();

int transmission_choice_update(void)
{
    int v1;
    int v2;
    int v3;

    v1 = choice_box_update_input();
    if ((unsigned int)(v1 < 2) != 0 && v1 >= 0) {
        *(char *)&g_gtmain_prestart_gear_select = 0;
        play_race_sfx(4);
    } else {
        v2 = start_countdown_seconds;
        if (v2 == 0) {
            *(char *)&g_gtmain_prestart_gear_select = 0;
        }
    }
    v3 = g_gtmain_footer_choice_index;
    return set_player_transmission((unsigned char)(v3 != 0));
}
