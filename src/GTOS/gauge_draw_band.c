typedef union {
    struct { short x0, y0, x1, y1; } s;
    int w[2];
} R;
static __inline__ R make_rect(short x0, short y0, short x1, short y1)
{
    R r;
    r.s.x0 = x0;
    r.s.y0 = y0;
    r.s.x1 = x1;
    r.s.y1 = y1;
    return r;
}
int clamp_int(int, int, int);
int gauge_scale_x(int, int);
int menu_palette_color(int, int);
void add_rect_f4(int, R *, int);
void add_draw_mode(int, int);

void gauge_draw_band(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9)
{
    int x0 = clamp_int(a1, a3, a4);
    int x1 = clamp_int(a2, a3, a4);
    int w;

    x0 = a5 + gauge_scale_x(x0 - a3, a6);
    x1 = a5 + gauge_scale_x(x1 - a3, a6);
    w = x1 - x0;
    if (w + 1 > 0) {
        R r = make_rect(x0, a7 + 1, x0 + w, a7 + 6);
        add_rect_f4(a0, &r, menu_palette_color(a8, a9));
        add_draw_mode(a0, 512);
    }
}
