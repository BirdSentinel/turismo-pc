#ifdef VERSION_US
extern int se_volume;

int get_sfx_volume_us(void)
{
    return *(unsigned short *)&se_volume;
}
#endif
