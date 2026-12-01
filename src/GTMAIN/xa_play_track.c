/* XA streaming: play the set track from its start, if one is set. */
extern int g_gtmain_xa_track_start_lba;
void xa_play(void);
void xa_play_track(void)
{
    if (g_gtmain_xa_track_start_lba != 0) {
        xa_play();
    }
}
