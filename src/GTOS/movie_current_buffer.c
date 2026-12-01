/* Movie: the shown buffer index, or -1 while the movie is off or still counting down. */
extern int g_gtos_course_movie_disp_buf_eu;
extern int g_gtos_eu_transition_active_flag;
extern int g_gtos_eu_vsync_tick_flag;
extern char g_gtos_eu_frame_wait_counter[];

int course_movie_shown_buf(void)
{
    int v1;
    int v2;
    char v3;
    char v4;
    int v5;

    v1 = *(char *)&g_gtos_eu_vsync_tick_flag;
    v2 = *(char *)&g_gtos_eu_transition_active_flag;
    if (((unsigned char)(v1 == 0) | (unsigned char)(v2 == 0)) == 0) {
        v3 = *(char *)g_gtos_eu_frame_wait_counter;
    if (v3 <= 0) {
        v5 = g_gtos_course_movie_disp_buf_eu;
        return v5;
    }
    v4 = v3;
    *(char *)g_gtos_eu_frame_wait_counter = v4 + -1;
    v5 = -1;
    return v5;
    } else {
        v5 = -1;
        return v5;
    }
}
