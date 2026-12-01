extern char g_gtmain_save_data_buf[];
extern int g_gtmain_save_data_checksum;
int compute_edc_checksum();
int crt_memcpy();

static int store_save_game_data(int dst_buf)
{
    int v1;

    v1 = (int)g_gtmain_save_data_buf;
    g_gtmain_save_data_checksum = compute_edc_checksum(v1, 0x6ba4);
    crt_memcpy(dst_buf, v1, 0x6ba8);
    return 0x6ba8;
}
asm("\t.globl\tgame_data_pack\ngame_data_pack = store_save_game_data\n");
