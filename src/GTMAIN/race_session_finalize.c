extern int replay_mode;
void save_player_car_record();
void finish_input_recording(void);
void save_championship_points();

void finalize_race_session(void)
{
    if (replay_mode != 1) {
        finish_input_recording();
        save_player_car_record();
        save_championship_points();
    }
}
