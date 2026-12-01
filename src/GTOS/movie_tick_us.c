#ifdef VERSION_US
/* Movie: each frame, after the start delay, decode the next frame pair when the decoder is idle and restart the movie when it ends. */
extern unsigned short g_gtos_course_movie_vram_xy_west[];
extern char g_gtos_course_movie_dec_buf_us[];
extern int g_gtos_us_transition_active_flag;
extern char g_gtos_us_transition_countdown[];
void course_movie_restart();
int movie_poll_status();
void movie_vlc_then_decode();

void movie_tick_us(void)
{
    if ((*(char *)&g_gtos_us_transition_active_flag) == 0)
        return;
    if (g_gtos_us_transition_countdown[0] > 0) {
        if (--g_gtos_us_transition_countdown[0] == 0)
            goto restart;
        return;
    }
    switch (movie_poll_status()) {
    case 0: {
        short *pair = (short *)g_gtos_course_movie_vram_xy_west + *(int *)g_gtos_course_movie_dec_buf_us * 2;
        movie_vlc_then_decode(pair[0], pair[1]);
        if (++(*(int *)g_gtos_course_movie_dec_buf_us) == 2)
            *(int *)g_gtos_course_movie_dec_buf_us = 0;
        break;
    }
    case 1:
        break;
    case 2:
    case 3:
        goto restart;
    }
    return;
restart:
    course_movie_restart();
}
#endif
