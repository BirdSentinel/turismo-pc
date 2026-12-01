#ifdef VERSION_US
extern int se_volume;

void set_sfx_volume_us(int volume)
{
    *(short *)&se_volume = volume;
}
#endif
