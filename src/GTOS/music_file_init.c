int music_file_pos = 0;
int xa_track_start = 0;
int xa_track_size = 0;
int cd_find_file();
int music_track_count();
int env_get_music_file();
void spu_set_cd_enable_us();
int CdPosToInt();

void music_file_init(void)
{
    int file[6];

    spu_set_cd_enable_us(1);
    if (music_track_count() != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        do {
        } while (cd_find_file(env_get_music_file(), file) != 0);
        music_file_pos = CdPosToInt(file);
#else
        if (cd_find_file(env_get_music_file(), file) == 0) {
            music_file_pos = CdPosToInt(file);
        }
#endif
    }
}
