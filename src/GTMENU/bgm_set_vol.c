extern int bgm_volume;

static void bgm_set_volume(int volume)
{
    *(short *)&bgm_volume = volume;
}
