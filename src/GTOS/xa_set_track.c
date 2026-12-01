#include "xa_track.h"

extern struct XaTrack *g_gtos_sysdat_xa_tracks;
extern int music_file_pos;
extern int xa_track_start;
extern int xa_track_size;
extern int k_gtmain_footer_choice_right_rect;
void cd_set_mode(unsigned char);
int cd_lba_advance(int, int);
void xa_stream_set_mode(int);
void xa_stream_set_filter(int, int);
#if defined(VERSION_US) || defined(VERSION_EU)
void xa_set_loop(int);
#else
void xa_set_loop_jp(int);
#endif
void xa_stream_set_range(int, int, int);

int xa_set_track(int track, int a1)
{
    int start, size, end;
    cd_set_mode(0);
    start = g_gtos_sysdat_xa_tracks[track].offset + music_file_pos;
    size = g_gtos_sysdat_xa_tracks[track].sectors << 11;
    xa_track_start = start;
    xa_track_size = size;
    end = cd_lba_advance(start, size);
    xa_stream_set_mode(0);
    xa_stream_set_filter(1, track & 3);
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_set_loop(a1);
#else
    xa_set_loop_jp(a1);
#endif
    xa_stream_set_range(start, end, 3);
    k_gtmain_footer_choice_right_rect = start;
    return 1;
}
