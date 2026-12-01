extern int se_volume;

static void sfx_set_volume(int volume)
{
    *(short *)&se_volume = volume;
}
