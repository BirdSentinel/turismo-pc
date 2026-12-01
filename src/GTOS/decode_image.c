/* MDEC still pictures: a picture is VLC-decoded, then the MDEC decodes it in
   16-pixel 24-bit columns, each loaded into VRAM from the DecDCTout callback. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

extern u_long *g_gtos_still_slice_buf;
extern int g_gtos_still_slice_words;
extern volatile int g_gtos_still_slices_remaining;
extern RECT g_gtos_still_upload_rect;
extern char g_gtos_mdec_still_rl_buf[];
void mdec_vlc_decode();
void DecDCTReset();
void DecDCTin();
void DecDCTout();
int DecDCToutCallback();

static void load_image_slice(void)
{
    LoadImage(&g_gtos_still_upload_rect, g_gtos_still_slice_buf);
    g_gtos_still_upload_rect.x += 24;
    DrawSync(0);
    g_gtos_still_slices_remaining = g_gtos_still_slices_remaining - 1;
    if (g_gtos_still_slices_remaining != 0) {
        DecDCTout(g_gtos_still_slice_buf, g_gtos_still_slice_words);
    }
}

void decode_image(u_short *data, RECT *rect)
{
    u_long *rl;
    int height;
    u_short y;
    u_long slice[5760];

    rl = (u_long *)g_gtos_mdec_still_rl_buf;
    g_gtos_still_slice_buf = slice;
    height = rect->h + 15 & ~15;
    g_gtos_still_slices_remaining = rect->w + 15 >> 4;
    g_gtos_still_upload_rect.x = rect->x;
    y = rect->y;
    g_gtos_still_upload_rect.w = 24;
    g_gtos_still_upload_rect.y = y;
    g_gtos_still_slice_words = height * 12;
    g_gtos_still_upload_rect.h = rect->h;
    mdec_vlc_decode(data, rl);
    DecDCTReset(1);
    DecDCToutCallback(load_image_slice);
    DecDCTin(rl, 1);
    DecDCTout(g_gtos_still_slice_buf, g_gtos_still_slice_words);
    do {
    } while (g_gtos_still_slices_remaining != 0);
    DecDCToutCallback(0);
}
