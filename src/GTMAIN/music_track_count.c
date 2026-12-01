extern int g_gtmain_sysdat_xa_count;

int music_track_count(void)
{
    int v1;

    v1 = *(short *)&g_gtmain_sysdat_xa_count;
    return v1;
}
