struct MenuBoundingRect {
    short x;
    short y;
    short w;
    short h;
} __attribute__((aligned(4)));

struct MenuBoundingRect circle_to_bounding_rect(int pt, int r)
{
    struct MenuBoundingRect res;
    int px = pt;
    int py = pt >> 16;

    res.x = px - r;
    res.y = py - r;
    res.w = (px + r) - (px - r);
    res.h = (py + r) - (py - r);
    return res;
}
