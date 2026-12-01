/* First step of a race session: memory report, display mode, fonts and cleared race state. */
#include <sys/types.h>
#include <libetc.h>
#include <stdio.h>

extern unsigned int g_crt_heap_end;
extern unsigned int g_crt_heap_cur;
void video_set_mode(int);
int video_set_disp_mask(int);
void clear_opponent_lineup(void);
void save_default_race_params(void);

#if defined(VERSION_US) || defined(VERSION_EU)
void xa_init_stream_sector_west(void);
void spu_enable_audio_west(void);
void load_font_page(int);
#ifdef VERSION_EU
void show_loading_screen_eu(void);
#else
void show_loading_screen_us(void);
#endif
#else
extern char g_gtmain_race_bgm_shuffle_bag[];
extern char g_gtmain_replay_bgm_shuffle_bag[];
void xa_init_stream_sector(void);
void spu_enable_audio(void);
void shuffle_init(char *, int);
#endif

void init_session(void)
{
    unsigned int start = g_crt_heap_end;
    unsigned int size = g_crt_heap_cur;
    unsigned int end = start + size;

    printf("Heap: area = %08X, size = %08X, end = %08X\n", start, size, end);
    printf("Menu: other = %08X\n", 0x28730);
    if (end > 0x801eff00U) {
        printf("Warning: not enough memory.\n");
    }
    printf("GAMESTATUS: %d byte\n", 27560);
#ifdef VERSION_EU
    video_set_mode(33);
#else
    video_set_mode(1);
#endif
    video_set_disp_mask(0);
#if defined(VERSION_US) || defined(VERSION_EU)
    VSync(0);
    load_font_page(5);
#ifdef VERSION_EU
    show_loading_screen_eu();
#else
    show_loading_screen_us();
#endif
    xa_init_stream_sector_west();
    spu_enable_audio_west();
#else
    xa_init_stream_sector();
    spu_enable_audio();
    shuffle_init(g_gtmain_race_bgm_shuffle_bag, 5);
    shuffle_init(g_gtmain_replay_bgm_shuffle_bag, 6);
#endif
    clear_opponent_lineup();
    save_default_race_params();
}
