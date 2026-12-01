int crt_getenv();

int find_sky_file_west(void)
{
    return crt_getenv((int)"sky.file");
}
