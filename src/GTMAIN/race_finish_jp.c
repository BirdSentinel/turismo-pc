extern int replay_mode;
extern int g_gtmain_active_event_kind;
void sort_race_standings();
void record_player_positions();
void commit_player_positions();
void championship_finish();
int special_event_finish();
void arcade_finish();
void time_attack_finish();
void battle_finish();
int play_finish_track();

void race_finish(void)
{
    unsigned char v1;

    if (replay_mode == 0) {
        sort_race_standings();
        record_player_positions();
        commit_player_positions();
    }
    v1 = *(unsigned char *)&g_gtmain_active_event_kind;
    switch (v1) {
    case 0:
        arcade_finish();
        play_finish_track();
        break;
    case 1:
        time_attack_finish();
        play_finish_track();
        break;
    case 2:
        battle_finish();
        play_finish_track();
        break;
    case 3:
        championship_finish();
        play_finish_track();
        break;
    case 5:
        special_event_finish();
        break;
    }
}
