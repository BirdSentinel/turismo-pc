extern unsigned char g_gtmain_sfx_volume_setting;
extern char *g_gtmain_sfx_entry_table;
void sfx_play_stereo(char *, int);

void play_race_sfx(int a0)
{
    int f;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    if (g_gtmain_sfx_volume_setting != 0) {
        return;
    }
#endif
    f = 0;
    if (a0 == 8 || a0 == 10) {
        f = 1;
    }
    sfx_play_stereo(g_gtmain_sfx_entry_table + a0 * 20, f);
}
