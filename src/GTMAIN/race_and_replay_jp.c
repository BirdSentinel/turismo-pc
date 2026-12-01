/* Runs a race and, when it ends with result 2, plays its replay. */
extern int replay_mode;
int run_race_loop();

int race_and_replay(void)
{
    int result;

    replay_mode = 0;
    result = run_race_loop();
    if (result == 2) {
        replay_mode = 1;
        run_race_loop();
    }
    return result;
}
