/* End of a two-player battle in the Western builds: an 8-second finish instead of Japan's 7. */
extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern int frame_rate;

void battle_finish(void)
{
    int fps;

    fps = frame_rate;
    g_gtmain_finish_phase = 6;
    g_gtmain_finish_phase_timer = fps << 3;
}
