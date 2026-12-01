extern char k_gtos_title_bg_frame_ptrs_jp[];
extern char k_gtos_title_btn_frame_ptrs_jp[];
extern char g_gtos_title_btn_vram_rects_jp[];
extern int g_gtos_title_btn_vram_rects_y_jp;
#if defined(VERSION_US)
extern char g_gtos_us_shared_scratch_buf[];
#elif defined(VERSION_EU)
extern char g_gtos_eu_shared_scratch_buf[];
#else
extern char g_gtos_jp_shared_scratch_buf[];
#endif
void decode_image();
int DrawSync();
int StoreImage();

#if defined(VERSION_US) || defined(VERSION_EU)
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#ifdef VERSION_US
#define TITLE_TILES g_gtos_title_tile_map_us
#define TITLE_RECTS g_gtos_title_btn_vram_rects_us
#define TITLE_LANGUAGE g_gtos_us_selected_language
#else
#define TITLE_TILES g_gtos_title_tile_map_eu_or_exit_us
#define TITLE_RECTS g_gtos_title_btn_vram_rects_eu
#define TITLE_LANGUAGE g_gtos_eu_selected_language
#endif

struct TitleEntry {
    int offset;
    int tail_reserved[2];
};

unsigned char TITLE_TILES[4 * 2 * 6] = {
#ifdef VERSION_EU
    14, 14, 14, 14, 14, 14,
    17, 17, 17, 17, 17, 17,
    18, 22, 19, 20, 22, 21,
    23, 27, 24, 25, 27, 26,
    29, 29, 29, 29, 29, 29,
    31, 31, 31, 31, 31, 31,
    35, 35, 35, 32, 33, 34,
    39, 39, 39, 36, 37, 38,
#else
    12, 12, 12, 12, 12, 12,
    15, 15, 15, 15, 15, 15,
    18, 22, 19, 20, 22, 21,
    23, 27, 24, 25, 27, 26,
    28, 28, 28, 28, 28, 28,
    30, 30, 30, 30, 30, 30,
    35, 35, 35, 32, 33, 34,
    39, 39, 39, 36, 37, 38,
#endif
};
#ifdef VERSION_US
asm("\t.globl\tg_gtos_title_tile_map_upper_us\ng_gtos_title_tile_map_upper_us = g_gtos_title_tile_map_us + 6\n");
#else
asm("\t.globl\tg_gtos_title_tile_map_upper_eu\ng_gtos_title_tile_map_upper_eu = g_gtos_title_tile_map_eu_or_exit_us + 6\n");
#endif
extern unsigned char TITLE_LANGUAGE;
RECT TITLE_RECTS[4] = {
    { 168, 336, 336, 40 },
    { 504, 336, 336, 40 },
    { 168, 376, 336, 40 },
    { 504, 376, 336, 40 },
};
#ifdef VERSION_US
asm("\t.globl\tg_gtos_title_btn_vram_rects_jp\ng_gtos_title_btn_vram_rects_jp = g_gtos_title_btn_vram_rects_us\n");
#else
asm("\t.globl\tg_gtos_title_btn_vram_rects_jp\ng_gtos_title_btn_vram_rects_jp = g_gtos_title_btn_vram_rects_eu\n");
#endif
int cd_load_file_retry(int, int, int, int);
#endif

void title_load_graphics(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
#ifdef VERSION_US
    extern unsigned char g_gtos_title_tile_map_upper_us[];
#else
    extern unsigned char g_gtos_title_tile_map_upper_eu[];
#endif
    struct TitleHeader {
        int lead_reserved[4];
        struct TitleEntry entry[12];
    };
    RECT rect;
    int i;
    char *archive;
    int images;
    unsigned char *upper;
    unsigned char *lower;

#ifdef VERSION_US
    archive = (char *)cd_load_file_retry((int)"title.dat", (int)(g_gtos_us_shared_scratch_buf + 0x40000), 0, 0);
#else
    archive = (char *)cd_load_file_retry((int)"title.dat", (int)(g_gtos_eu_shared_scratch_buf + 0x40000), 0, 0);
#endif
    i = 0;
    do {
        rect.x = (i & 3) * 240;
        rect.y = ((i >> 2) & 3) * 160;
        rect.w = 160;
        rect.h = 160;
        decode_image((int)(archive + ((struct TitleHeader *)archive)->entry[(i)].offset), (int)&rect);
    } while (++i < 12);

    i = 0;
#ifdef VERSION_US
    upper = g_gtos_title_tile_map_upper_us;
#else
    upper = g_gtos_title_tile_map_upper_eu;
#endif
#ifdef VERSION_US
    images = (int)g_gtos_us_shared_scratch_buf;
#else
    images = (int)g_gtos_eu_shared_scratch_buf;
#endif
    lower = TITLE_TILES;
    do {
        RECT *tile;
        int tileOffset = i * sizeof(RECT);
        rect.x = *(short *)(tileOffset + (int)TITLE_RECTS);
        rect.y = *(short *)(tileOffset + (int)&TITLE_RECTS[0].y);
        rect.w = 224;
        rect.h = 40;
        decode_image((int)(archive + ((struct TitleHeader *)archive)->entry[(*(unsigned char *)(((i << 2) + (i << 1)) * 2 + (int)upper + TITLE_LANGUAGE))].offset), (int)&rect);
        tile = (RECT *)(tileOffset + (int)TITLE_RECTS);
        StoreImage(tile, (u_long *)((i + 4) * 27840 + images));
        DrawSync(0);
        decode_image((int)(archive + ((struct TitleHeader *)archive)->entry[(*(unsigned char *)(((i << 1) + i) * 4 + (int)lower + TITLE_LANGUAGE))].offset), (int)&rect);
        StoreImage(tile, (u_long *)(i * 27840 + images));
        DrawSync(0);
    } while (++i < 4);
#else
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    short local_30[4];
    int v7;
    int v6;
    int v8;
    int v9;
    int v10;
    int v11;
    int v12;
    int v14;
    int v13;
    int v15;
    unsigned short v16;
    int v17;
    int v18;

    v1 = 0;
    v2 = 160;
    v3 = (int)k_gtos_title_bg_frame_ptrs_jp;
    do {
        local_30[0] = (v1 & 3) * 240;
        local_30[1] = ((v1 >> 2) & 3) * 160;
        local_30[2] = v2;
        local_30[3] = v2;
        decode_image(((int *)v3)[v1], (int)&local_30);
    } while (++v1 < 12);

    v1 = 0;
    v9 = (int)g_gtos_title_btn_vram_rects_jp;
    v10 = (int)g_gtos_jp_shared_scratch_buf;
    v7 = 0xe0;
    v11 = 0x28;
    v12 = (int)k_gtos_title_btn_frame_ptrs_jp;
    do {
        v13 = v1 * 8;
        v14 = v13 + v9;
        v15 = v13 - v1;
        StoreImage(v14, ((v15 << 4) - v15 << 8) + v10);
        DrawSync(0);
        local_30[0] = *(short *)((int)g_gtos_title_btn_vram_rects_jp + v13);
        v16 = *(unsigned short *)((int)&g_gtos_title_btn_vram_rects_y_jp + v13);
        local_30[2] = v7;
        local_30[3] = v11;
        local_30[1] = v16;
        decode_image(*(int *)((v1 << 2) + v12), (int)&local_30);
        StoreImage(v14, (v1 + 4) * 26880 + v10);
        DrawSync(0);
    } while (++v1 < 4);
#endif
}
