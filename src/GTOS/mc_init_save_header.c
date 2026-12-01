extern char g_gtos_mc_save_area[];
extern char g_gtos_mc_op_ctx[];
extern unsigned char k_gtos_mc_icon_game_save_lzss[];
extern unsigned char k_gtos_mc_icon_replay_save_lzss[];
extern unsigned char k_gtos_mc_icon_setting_save_lzss[];

void crt_memset();
int game_data_pack(int);
void *lz77_decompress(unsigned char *, unsigned char *, int);
unsigned short jis_to_sjis_gtos(unsigned short);

extern char g_gtos_gpu_pkt_pool0[];
#define SAVE_DATA (g_gtos_gpu_pkt_pool0 + 2 * 0x10000)

void mc_init_save_header(void)
{
    char *save = SAVE_DATA;
    char *desc = g_gtos_mc_op_ctx;
    unsigned char *title;
    char *out;
    unsigned int ch;

    crt_memset((int)save, 0, 0x1f000);
    title = (unsigned char *)desc + 16;
    if (g_gtos_mc_op_ctx[9] == 0) {
        ch = ((unsigned char *)desc)[16];
        *(short *)save = 0x4353;
#if defined(VERSION_US) || defined(VERSION_EU)
        SAVE_DATA[2] = 0x11;
#else
        SAVE_DATA[2] = 0x13;
#endif
        SAVE_DATA[3] = *(int *)(g_gtos_mc_op_ctx + 4);
        if (ch != 0) {
            out = save;
        next_char:
            ch = (ch << 8) | title[1];
            title += 2;
            ch = jis_to_sjis_gtos(ch & 0x7f7f);
            out[4] = ch >> 8;
            out[5] = ch;
            ch = *title;
            out += 2;
            if (ch != 0)
                goto next_char;
        }
        switch (desc[8]) {
        case 2:
            lz77_decompress((unsigned char *)save + 96, k_gtos_mc_icon_setting_save_lzss, 416);
            break;
        case 1:
            lz77_decompress((unsigned char *)save + 96, k_gtos_mc_icon_replay_save_lzss, 416);
            break;
        case 0:
        default:
            lz77_decompress((unsigned char *)save + 96, k_gtos_mc_icon_game_save_lzss, 416);
            game_data_pack(*(int *)desc + 512);
            break;
        }
    }
}
