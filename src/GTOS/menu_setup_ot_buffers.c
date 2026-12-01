#include <sys/types.h>
#include <stdio.h>
extern char g_gtos_ot_double_buf[];
extern char g_gtos_gpu_pkt_pool0[];
extern char g_gtos_gpu_pkt_pool1[];
extern char g_gtos_mc_save_area[];
extern char g_gtmain_shared_kanji_cache[];
extern char g_gtmain_shared_kanji_cache_end[];
asm("\t.comm\tg_gtmain_shared_kanji_cache_end, 1\n");
void ot_init_and_clear();
void prim_buf_init();

void menu_setup_ot_buffers(void)
{
    char *otag1;
    char *otag2;
    char *pkt1;
    char *pkt2;

    otag1 = g_gtos_ot_double_buf;
    otag2 = g_gtos_ot_double_buf + 20480;
    ot_init_and_clear(otag1, otag2, 0x1400);
    pkt1 = g_gtos_gpu_pkt_pool0;
    pkt2 = g_gtos_gpu_pkt_pool1;
    prim_buf_init(pkt1, pkt2, 0x10000);
    printf("otag 1 : %x\n", otag1);
    printf("otag 2 : %x\n", otag2);
    printf("otag size : %x\n", 0x1400);
    printf("packet 1 : %x\n", pkt1);
    printf("packet 2 : %x\n", pkt2);
    printf("packet size : %x\n", 0x10000);
    printf("save data area : %x (size=%x)\n", g_gtos_mc_save_area, 0x1f000);
    printf("kanji cache area : %x (size=%x)\n", g_gtmain_shared_kanji_cache, g_gtmain_shared_kanji_cache_end);
}
