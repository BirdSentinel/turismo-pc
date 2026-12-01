int crt_getenv();
int find_sky_or_music_file(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    return crt_getenv((int)"music.file");
#else
    return crt_getenv((int)"sky.file");
#endif
}
