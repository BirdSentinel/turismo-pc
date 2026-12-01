extern char g_gtos_preview_movie_disp_buf[];
extern int g_gtos_preview_movie_ready;
extern char g_gtos_preview_movie_frames[];

void course_movie_frame_done(void)
{
    int v1;
    int v2;

    v1 = *(int *)g_gtos_preview_movie_disp_buf + 1;
    *(int *)g_gtos_preview_movie_disp_buf = v1;
    if (v1 == 2) {
        *(int *)g_gtos_preview_movie_disp_buf = 0;
    }
    v2 = *(int *)g_gtos_preview_movie_frames;
    *(char *)&g_gtos_preview_movie_ready = 1;
    *(int *)g_gtos_preview_movie_frames = v2 + 1;
}
