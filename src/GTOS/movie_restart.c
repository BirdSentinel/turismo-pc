/* Movie: reset the playback state and start the movie again. */
extern int g_gtos_course_movie_disp_buf_eu;
extern int g_gtos_course_movie_dec_buf_eu;
extern int g_gtos_eu_movie_frame_counter;
void movie_start(void);

void course_movie_restart(void)
{
    g_gtos_course_movie_disp_buf_eu = 0;
    g_gtos_course_movie_dec_buf_eu = 1;
    g_gtos_eu_movie_frame_counter = 1;
    movie_start();
}

#ifndef VERSION_US
extern char g_gtos_course_movie_vram_xy_jp[];
extern char g_gtos_preview_movie_dec_buf[];
extern char g_gtos_preview_movie_active;
extern int g_gtos_preview_movie_delay;
void course_movie_restart();
int movie_poll_status();
void movie_vlc_then_decode();

void course_movie_update(void)
{
    char count;

    if (!g_gtos_preview_movie_active)
        return;

    count = *(char *)&g_gtos_preview_movie_delay;
    if (count > 0) {
        --count;
        *(char *)&g_gtos_preview_movie_delay = count;
        if (count == 0)
            goto restart;
        return;
    }

    switch (movie_poll_status()) {
    case 0: {
        short *entry = (short *)g_gtos_course_movie_vram_xy_jp + *(int *)g_gtos_preview_movie_dec_buf * 2;
        movie_vlc_then_decode(entry[0], entry[1]);
        if (++(*(int *)g_gtos_preview_movie_dec_buf) == 2)
            (*(int *)g_gtos_preview_movie_dec_buf) = 0;
        break;
    }
    case 1:
        break;
    case 2:
    case 3:
    restart:
        course_movie_restart();
        break;
    }
}
#endif
