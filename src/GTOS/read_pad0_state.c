extern char g_gtos_title_pad_state[];
int pad_raw_buffer();
void player_pad_update();

int read_pad0_state(void)
{
    int v1;
    int v2;

    v1 = pad_raw_buffer(0);
    v2 = (int)g_gtos_title_pad_state;
    player_pad_update(v2, v1);
    return v2;
}
