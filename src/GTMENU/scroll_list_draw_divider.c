struct ScrollDividerLineRect {
    short x0;
    short y0;
    short x1;
    short y1;
} __attribute__((aligned(4)));
void draw_line_f2(int, struct ScrollDividerLineRect *, int);

void scroll_list_draw_divider(int ot, short x, short y, short w, short h)
{
    struct ScrollDividerLineRect r;
    struct ScrollDividerLineRect line_rect;
    short x1 = x + w;

    line_rect.x0 = x;
    line_rect.x1 = x1;
    line_rect.y0 = y + h;
    line_rect.y1 = y + h;
    r = line_rect;
    draw_line_f2(ot, &r, 0x00606060);
}
