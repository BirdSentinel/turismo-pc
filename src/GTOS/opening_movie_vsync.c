#ifndef VERSION_EU
extern volatile short g_gtos_movie_ready_frame_count;
extern short g_gtos_intro_flip_pending;
extern short g_gtos_intro_vsync_ticks;
void opening_movie_flip_disp(void);

void opening_movie_vsync(void)
{
    if (++g_gtos_intro_vsync_ticks >= 2 && g_gtos_intro_flip_pending < g_gtos_movie_ready_frame_count) {
        --g_gtos_movie_ready_frame_count;
        opening_movie_flip_disp();
    }
}
#endif
