void *emit_tpage_prim(unsigned int *, unsigned short);
void *emit_sprt_prim(unsigned int *, unsigned int, unsigned int, unsigned int, unsigned int);

void draw_end_screen_strips(unsigned int *ot, int xy, unsigned int uv, int tpage)
{
    int x;
    unsigned int rgb;
    int y;

    x = (int)((unsigned int)xy << 16) >> 16;
    rgb = 0x808080;
    y = xy >> 0x10;
    emit_sprt_prim(ot, xy, uv, 0xf00100, rgb);
    emit_tpage_prim(ot, tpage | 0x2c0);
    emit_sprt_prim(ot, ((x + 256) & 0xffff) | ((unsigned int)y << 16), uv, 0xf00040, rgb);
    emit_tpage_prim(ot, (tpage + 2) | 0x2c0);
}
