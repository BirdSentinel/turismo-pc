volatile short g_gtos_movie_ready_frame_count = 0;

#ifdef VERSION_EU
void opening_movie_flip_disp(void);
#endif

void opening_movie_frame_ready(void)
{
    g_gtos_movie_ready_frame_count = g_gtos_movie_ready_frame_count + 1;
    (void) g_gtos_movie_ready_frame_count;
#ifdef VERSION_EU
    g_gtos_movie_ready_frame_count = 0;
    opening_movie_flip_disp();
#endif
}
