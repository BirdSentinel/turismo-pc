#if defined(VERSION_US) || defined(VERSION_EU)
typedef union {
    struct {
        short x0, y0, x1, y1;
    } point;
    unsigned int words[2];
} BarRect;

int pack_gray_rgb(int);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);

void options_meter_bar_draw(unsigned int *ot, int x, int y, int brightness, int value)
{
    BarRect rect;
    int i;
    int filled = (value + 8) >> 4;
    int bright = pack_gray_rgb(brightness);
    int dim = pack_gray_rgb(brightness >> 2);

    for (i = 0; i < 16; i++, x += 5) {
        BarRect bounds = { { x, y + 2, x + 3, y + 13 } };
        rect = bounds;
        {
            int color = dim;
            if (i < filled)
                color = bright;
            add_rect_f4(ot, rect.words, color);
        }
    }
}
#endif
