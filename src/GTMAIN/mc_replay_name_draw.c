/* Memory card replay save: draws the on-screen keyboard for the replay's title. */
char g_gtmain_replay_title_kb_state[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 31, 0, 0, 0, 0, 0 };
void keyboard_draw();
void mc_replay_name_draw(int ot, int x, int y, int fb_y, int shade)
{
    keyboard_draw(ot, (int)g_gtmain_replay_title_kb_state, x + 0x20, y + 0x30, shade);
}
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\treplay_name_draw\nreplay_name_draw = mc_replay_name_draw\n");
#endif
