extern int replay_mode;
extern int g_gtmain_us_finish_phase;
extern int g_gtmain_us_finish_phase_timer;
extern int frame_rate;
void sort_race_standings();
void record_player_positions();

void arcade_finish(void)
{
    int fps;
    int v2;

    *(short *)&g_gtmain_us_finish_phase = 7;
    fps = frame_rate;
    v2 = replay_mode;
    *(short *)&g_gtmain_us_finish_phase_timer = (short)(fps << 3);
    if (v2 == 0) {
        sort_race_standings();
        record_player_positions();
    }
}
