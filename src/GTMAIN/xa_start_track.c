/* XA streaming: start the set track (resumed in Japan, played from its start in the Western builds). */
extern int g_gtmain_xa_track_start_lba;
#if defined(VERSION_US) || defined(VERSION_EU)
void xa_play(void);
#else
void xa_resume(void);
#endif
void xa_start_track(void)
{
    if (g_gtmain_xa_track_start_lba != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        xa_play();
#else
        xa_resume();
#endif
    }
}
