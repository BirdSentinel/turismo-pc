/* Movie: streams one clip of STREAM.DAT, its sectors taken from SYSTEM.DAT's clip table. */
struct MovieClip {
    int sector;     /* first sector, from the start of STREAM.DAT */
    int sectors;
};

extern int g_gtos_stream_dat_base_lba;
extern int g_gtos_sysdat_stream_movies;   /* struct MovieClip * */
void movie_set_sectors(int first, int count);

void movie_select_clip(int clip)
{
    struct MovieClip *entry;

    /* kept: the plain form compiles differently; cause not established */
    entry = (struct MovieClip *)((clip << 3) + g_gtos_sysdat_stream_movies);
    movie_set_sectors(entry->sector + g_gtos_stream_dat_base_lba, entry->sectors);
}
