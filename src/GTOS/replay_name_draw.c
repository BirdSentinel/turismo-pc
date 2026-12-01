/* Replay name entry: the on-screen keyboard's edit state and its draw routine. */
char g_gtos_mc_osk_edit_state[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 31, 0, 0, 0, 0, 0 };
void keyboard_draw();

void replay_name_draw(int ot, int x, int y, int state, int shade)
{
    keyboard_draw(ot, g_gtos_mc_osk_edit_state, x + 32, y + 48, shade);
}
