/* The BGM volume, 0 to 0x3fff. */
extern int bgm_volume;

int bgm_get_volume(void)
{
    return *(unsigned short *)&bgm_volume;
}
