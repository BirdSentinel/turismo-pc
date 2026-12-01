int crt_getenv();
int sound_archive_path(void)
{
    return crt_getenv((int)"sound");
}
