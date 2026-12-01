/* Point the movie stream at clip `movie` of STREAM.DAT, using system.dat's table
   of (sector offset, sector count) pairs. */

extern int g_gtend_stream_dat_lba;
extern char g_system_dat_buf[];
void movie_set_sectors();

void stream_dat_select_movie(int movie)
{
    int *clip;

    clip = (int *)((movie << 3) + *(int *)(g_system_dat_buf + 0x40));
    movie_set_sectors(clip[0] + g_gtend_stream_dat_lba, clip[1]);
}
