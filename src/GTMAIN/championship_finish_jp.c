extern int g_gtmain_is_single_race_flag;
extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern int frame_rate;
extern int g_gtmain_active_stage_phase;
void generate_qualifying_times();
void sort_race_standings();
void record_player_positions();
void commit_player_positions();
void snapshot_race_standings(void);
int championship_qualifying_target();

void championship_finish(void)
{
    unsigned char stage;
    int base_key;
    int single_race;
    int phase;
    int fps;

    stage = *(unsigned char *)&g_gtmain_active_stage_phase;
    if (stage != 2) {
        if (stage == 0) {
            base_key = championship_qualifying_target();
            generate_qualifying_times(base_key);
            g_gtmain_finish_phase = 6;
        } else {
            single_race = *(char *)&g_gtmain_is_single_race_flag;
            if (single_race == 0) {
                phase = 9;
            } else {
                phase = 6;
            }
            g_gtmain_finish_phase = phase;
        }
        fps = frame_rate;
        g_gtmain_finish_phase_timer = fps * 5;
        sort_race_standings();
        record_player_positions();
        commit_player_positions();
        snapshot_race_standings();
    }
}
