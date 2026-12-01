/* Runs a race and, when it ends with result 2, plays its replay. */
extern int replay_mode;
extern char g_gtmain_us_race_finished_flag;
int run_race_loop();

int race_and_replay(void)
{
    int result;

    g_gtmain_us_race_finished_flag = 0;
    replay_mode = 0;
    result = run_race_loop();
    if (result == 2) {
        replay_mode = 1;
        run_race_loop();
    }
    return result;
}
