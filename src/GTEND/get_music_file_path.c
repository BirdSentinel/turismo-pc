int crt_getenv();

int get_music_file_path_gtend(void)
{
    return crt_getenv("music.file");
}
