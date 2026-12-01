#ifdef VERSION_EU
extern int se_volume;

void set_sfx_volume_eu(int volume)
{
    *(short *)&se_volume = volume;
}
#endif
