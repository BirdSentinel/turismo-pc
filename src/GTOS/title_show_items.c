/* Title menu items: bit i of shown loads item i's picture (image i + 4) into
   VRAM, a clear bit the plain picture under it (image i). */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#if defined(VERSION_US) || defined(VERSION_EU)
#define IMAGE_BYTES 27840
#else
#define IMAGE_BYTES 26880
#endif

extern char g_gtos_title_btn_vram_rects_jp[];
#if defined(VERSION_US)
extern char g_gtos_us_shared_scratch_buf[];
#elif defined(VERSION_EU)
extern char g_gtos_eu_shared_scratch_buf[];
#else
extern char g_gtos_jp_shared_scratch_buf[];
#endif

void title_show_items(int shown)
{
    int i = 0;
    int image;

    do {
        image = (shown & 1) * 4 + i;
#if defined(VERSION_US)
        LoadImage((RECT *)g_gtos_title_btn_vram_rects_jp + i, (u_long *)(g_gtos_us_shared_scratch_buf + image * IMAGE_BYTES));
#elif defined(VERSION_EU)
        LoadImage((RECT *)g_gtos_title_btn_vram_rects_jp + i, (u_long *)(g_gtos_eu_shared_scratch_buf + image * IMAGE_BYTES));
#else
        LoadImage((RECT *)g_gtos_title_btn_vram_rects_jp + i, (u_long *)(g_gtos_jp_shared_scratch_buf + image * IMAGE_BYTES));
#endif
        DrawSync(0);
        ++i;
        shown >>= 1;
    } while (i < 4);
}
