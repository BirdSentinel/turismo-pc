extern int g_gtend_music_file_lba;
int cd_file_query_gtend();
int system_dat_music_count_gtend();
int get_music_file_path_gtend();
void spu_set_cd_enable_us();
int CdPosToInt();

void music_file_locate_us(void)
{
    int cd_file[6];

    spu_set_cd_enable_us(1);
    if (system_dat_music_count_gtend() != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        do {
        } while (cd_file_query_gtend(get_music_file_path_gtend(), (int)&cd_file) != 0);
        g_gtend_music_file_lba = CdPosToInt((int)&cd_file);
#else
        int v1 = get_music_file_path_gtend();
        if (cd_file_query_gtend(v1, (int)&cd_file) == 0) {
            g_gtend_music_file_lba = CdPosToInt((int)&cd_file);
        }
#endif
    }
}
