extern unsigned char g_gtmain_bgm_music_setting;
extern signed char g_gtmain_xa_music_playing;
extern short xa_repeat;
extern unsigned char g_gtmain_xa_track_finished_flag;
void xa_start_track(void);

#ifdef VERSION_US
int xa_resume_if_active_us(void);
#elif defined(VERSION_EU)
int xa_resume_if_active_eu(void);
#else
#endif

void restart_xa_track(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_bgm_music_setting != 0 &&
#else
    if (g_gtmain_bgm_music_setting == 0 &&
#endif
        g_gtmain_xa_music_playing != 0) {
        if (xa_repeat == 0 && g_gtmain_xa_track_finished_flag != 0) {
            g_gtmain_xa_music_playing = 0;
        } else {
#ifdef VERSION_US
            xa_resume_if_active_us();
#elif defined(VERSION_EU)
            xa_resume_if_active_eu();
#else
            xa_start_track();
#endif
        }
    }
}
