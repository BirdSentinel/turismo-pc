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
int menu_palette_color(int, int);
void add_rect_f4(int, R *, int);

void draw_color_swatch(int a0, int a1, int a2, int a3, int a4)
{
    R r;
    R *rp = &r;
    r = make_rect(a1 + 1, a2 + 1, a1 + 12, a2 + 12);
    add_rect_f4(a0, rp, menu_palette_color(a3, a4));
    r = make_rect(a1, a2, a1 + 13, a2 + 13);
    add_rect_f4(a0, rp, 0);
}
