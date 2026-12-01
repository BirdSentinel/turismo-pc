/* The GTENV setting naming the music file. */
int crt_getenv();

int env_get_music_file(void)
{
    return crt_getenv("music.file");
}
