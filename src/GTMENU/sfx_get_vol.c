#if !defined(VERSION_US) && !defined(VERSION_EU)
extern int se_volume;

int sfx_get_volume(void)
{
    return *(unsigned short *)&se_volume;
}
#endif
