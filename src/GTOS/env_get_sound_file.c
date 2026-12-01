int crt_getenv();
int crt_getenv();

int env_get_sound_file(void)
{
    return crt_getenv((int)"sound");
}
