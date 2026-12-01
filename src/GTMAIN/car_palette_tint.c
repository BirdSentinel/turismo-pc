int blend_color16();

void tint_car_palette(unsigned short *dst, unsigned short *src, unsigned char *color, unsigned short *mask)
{
    int r;
    int g;
    int b;
    int rgb;
    int alpha;
    int y;
    int x;
    unsigned short *d;
    unsigned short *s;
    int bits;
    int p;

    r = color[0] >> 3;
    g = color[1] >> 3;
    rgb = r | (g << 5);
    b = color[2] >> 3;
    rgb |= b << 10;
    alpha = color[3];
    alpha = alpha * 4096 / 100;
    for (y = 0; y < 16; y++) {
        d = (unsigned short *)((y << 5) + (int)dst);
        s = (unsigned short *)((y << 5) + (int)src);
        x = 0;
        bits = mask[y];
        for (; x < 16; x++) {
            int texel;

            texel = s[x];
            __asm__ ("" : "=r"(texel) : "0"(texel), "r"(&s[x]));
            p = texel;
            if ((p & 0x7fff) != 0) {
                if (((bits >> x) & 1) == 0) {
                    p = blend_color16((unsigned short)p, (unsigned short)rgb, (short)alpha);
                }
                if ((unsigned short)p == 0) {
                    p |= 0x8000;
                }
            }
            d[x] = p;
        }
    }
}
