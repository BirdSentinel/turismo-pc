#ifdef VERSION_EU
extern int se_volume;

int get_sfx_volume_eu(void)
{
    return *(unsigned short *)&se_volume;
}
#endif
