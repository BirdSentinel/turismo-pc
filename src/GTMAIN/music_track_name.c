extern int g_gtmain_sysdat_xa_names;
int packed_str_at();

int music_track_name(int track_index)
{
    return packed_str_at(g_gtmain_sysdat_xa_names, track_index) + 1;
}
