typedef struct {
    unsigned char pad_0[0x304];
    int drawBuf;
} RenderScratch;

extern int g_gtmain_front_buffer_idx;
void draw_sky_backdrop(RenderScratch *);
void draw_sky_mesh(RenderScratch *, int);

void draw_sky(RenderScratch *ctx, int drawBuf, int view)
{
    int idx;

    ctx->drawBuf = drawBuf;
    idx = view - 1;
    if (view == 0) {
        idx = g_gtmain_front_buffer_idx;
    }
    draw_sky_mesh(ctx, idx);
    draw_sky_backdrop(ctx);
}
