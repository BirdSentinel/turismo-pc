extern char g_gtos_preview_movie_active;
extern int g_gtos_preview_movie_ready;
extern int g_gtos_preview_movie_delay;
extern int g_gtos_preview_movie_skip;
void movie_select_clip();

void course_movie_select(int clip_id)
{
    g_gtos_preview_movie_active = 1;
    *(char *)&g_gtos_preview_movie_delay = 0xf;
    *(char *)&g_gtos_preview_movie_ready = 0;
    *(char *)&g_gtos_preview_movie_skip = 2;
    movie_select_clip(clip_id & 0xff);
}
