extern int g_gtmain_xa_play_loop_flag;
extern int g_gtmain_active_xa_track_id;
extern char g_gtmain_xa_music_playing;
extern unsigned char g_gtmain_bgm_music_setting;
int xa_song_track();
int xa_set_track();
void xa_play_track(void);

#if defined(VERSION_US) || defined(VERSION_EU)
void xa_start_track(void);
#endif

void play_xa_track(int track_id, int loop)
{
    unsigned char v1;
    int v2;

    v1 = g_gtmain_bgm_music_setting;
    *(char *)&g_gtmain_xa_music_playing = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (v1 != 0 && track_id >= 0)
#else
    if (v1 == 0 && track_id >= 0)
#endif
    {
        v2 = xa_song_track(track_id);
        xa_set_track(v2, loop);
#if defined(VERSION_US) || defined(VERSION_EU)
        xa_start_track();
#else
        xa_play_track();
#endif
        *(char *)&g_gtmain_xa_music_playing = 1;
        if (loop != 0) {
            *(char *)&g_gtmain_active_xa_track_id = track_id;
        } else {
            *(char *)&g_gtmain_active_xa_track_id = -1;
        }
        *(char *)&g_gtmain_xa_play_loop_flag = loop;
    }
}
