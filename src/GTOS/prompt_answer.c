void menu_play_sfx(int);
void mc_set_state(int);

int mc_handle_prompt_answer(int answer, int cancel_state, int cancel_sound, int first_state, int first_sound, int second_state, int second_sound)
{
    if (answer == -2) {
        menu_play_sfx(cancel_sound);
        mc_set_state(cancel_state);
    } else if (answer != -1) {
        if (answer == 0) {
            menu_play_sfx(first_sound);
            if (first_state < 0) {
                return -1;
            }
            mc_set_state(first_state);
        } else {
            menu_play_sfx(second_sound);
            if (second_state < 0) {
                return -1;
            }
            mc_set_state(second_state);
        }
    }
    return 0;
}
