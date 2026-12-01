extern char g_gtos_save_game_ram[];
extern int g_gtos_save_game_edc;
int calc_edc();
int crt_memcpy();

int game_data_pack(int dst_buf)
{
    int v1;

    v1 = (int)g_gtos_save_game_ram;
    g_gtos_save_game_edc = calc_edc(v1, 0x6ba4);
    crt_memcpy(dst_buf, v1, 0x6ba8);
    return 0x6ba8;
}
