int crt_getenv();
int music_archive_path(void)
{
    return crt_getenv((int)"music.file");
}
