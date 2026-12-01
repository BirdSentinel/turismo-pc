struct HitTestRect {
    short x;
    short y;
    short w;
    short h;
};

int rect_contains_point(struct HitTestRect r, short px, short py)
{
    if (px >= r.x && px < r.x + r.w && py >= r.y && py < r.y + r.h) {
        return 1;
    }
    return 0;
}
