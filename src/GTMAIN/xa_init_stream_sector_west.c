extern int g_gtmain_xa_base_lba_us;
int cd_file_query_gtend();
int music_track_count();
int find_sky_or_music_file();
void spu_set_cd_audio_enable();
int CdPosToInt();
void xa_init_stream_sector_west(void)
{
    int file[6];

    spu_set_cd_audio_enable(1);
    if (music_track_count() != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        do {
        } while (cd_file_query_gtend(find_sky_or_music_file(), file) != 0);
        g_gtmain_xa_base_lba_us = CdPosToInt(file);
#else
        if (cd_file_query_gtend(find_sky_or_music_file(), file) == 0) {
            g_gtmain_xa_base_lba_us = CdPosToInt(file);
        }
#endif
    }
}
