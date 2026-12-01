extern int g_gtmain_xa_base_lba;
int cd_file_query_gtend();
int music_track_count();
int music_archive_path();
void spu_set_cd_audio_enable();
int CdPosToInt();
void xa_init_stream_sector(void)
{
    int v1;
    int cd_file[6];

    spu_set_cd_audio_enable(1);
    if (music_track_count() != 0) {
        v1 = music_archive_path();
        if (cd_file_query_gtend(v1, (int)&cd_file) == 0) {
            g_gtmain_xa_base_lba = CdPosToInt((int)&cd_file);
        }
    }
}
