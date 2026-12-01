/* Resets the pad record. */
extern char g_gtos_title_pad_state[];
void player_pad_init();

void reset_pad(void)
{
    player_pad_init(g_gtos_title_pad_state);
}
