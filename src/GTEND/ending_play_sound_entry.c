/* Plays entry idx of a table of 20-byte sound entries; no routine calls it. */
extern int g_gtend_sfx_entry_table;
void sound_entry_play_stereo();

static void ending_play_sound_entry(int idx)
{
    sound_entry_play_stereo(((idx << 2) + idx << 2) + g_gtend_sfx_entry_table, 0);
}
