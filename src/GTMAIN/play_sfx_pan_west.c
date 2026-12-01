/* Plays effect id from the effect table at a volume, pan and voice priority. */
extern int g_gtmain_eu_sfx_entries_ptr;
void sfx_play_entry();

void play_sfx_pan_west(int id, int vol, int pan, int prio)
{
    sfx_play_entry(id * 20 + g_gtmain_eu_sfx_entries_ptr, vol, pan, prio);
}
