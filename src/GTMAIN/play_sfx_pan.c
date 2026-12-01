/* Plays effect id from the race effect table at a volume, pan and voice priority while
 * the effect volume setting is 0. */
extern int g_gtmain_sfx_entry_table;
extern unsigned char g_gtmain_sfx_volume_setting;
void sfx_play_entry();

void play_sfx_pan(int id, int vol, int pan, int prio)
{
    if (g_gtmain_sfx_volume_setting == 0) {
        sfx_play_entry(id * 20 + g_gtmain_sfx_entry_table, vol, pan, prio);
    }
}
