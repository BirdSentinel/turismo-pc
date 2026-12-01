#include "xa_track.h"

extern struct XaTrack *g_gtmain_sysdat_xa_tracks;
extern int g_gtmain_xa_base_lba;
extern int g_gtmain_xa_track_start_lba;
extern int g_gtmain_xa_track_byte_size;
extern int g_gtmain_xa_cur_sector;
void cd_set_drive_mode(unsigned char);
int xa_end_sector(int, int);
void xa_set_mode(int);
void xa_set_filter(int, int);
#if defined(VERSION_US) || defined(VERSION_EU)
void font_set_spacing(int);
#else
void xa_set_repeat(int);
#endif
void xa_set_range(int, int, int);

int xa_set_track(int track, int a1)
{
    struct XaTrack *entry;
    int start;
    int size;
    int end;
    cd_set_drive_mode(0);
    entry = &g_gtmain_sysdat_xa_tracks[track];
    start = entry->offset + g_gtmain_xa_base_lba;
    size = entry->sectors << 11;
    g_gtmain_xa_track_start_lba = start;
    g_gtmain_xa_track_byte_size = size;
    end = xa_end_sector(start, size);
    xa_set_mode(0);
    xa_set_filter(1, track & 3);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_set_spacing(a1);
#else
    xa_set_repeat(a1);
#endif
    xa_set_range(start, end, 3);
    g_gtmain_xa_cur_sector = start;
    return 1;
}
