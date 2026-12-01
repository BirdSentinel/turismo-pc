typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) Box80017598;

void draw_filled_rect(int, Box80017598 *, int);

void draw_pal_letterbox(int a0)
{
    Box80017598 r;
    Box80017598 t1;
    Box80017598 t2;

    t1.x0 = 0;
    t1.y0 = 0;
    t1.x1 = 639;
    t1.y1 = 15;
    r = t1;
    draw_filled_rect(a0, &r, 0);
    t2.x0 = 0;
    t2.y0 = 496;
    t2.x1 = 639;
    t2.y1 = 511;
    r = t2;
    draw_filled_rect(a0, &r, 0);
}
