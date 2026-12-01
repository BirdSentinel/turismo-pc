int crt_getenv();

int get_sound_archive_path(void)
{
    return crt_getenv("sound");
}
