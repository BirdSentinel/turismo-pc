#ifdef VERSION_EU
void car_preview_set_viewport();
int car_preview_draw();
void draw_logo();

void draw_logo(int, int, int);

typedef union {
    struct { short x, y; } coords;
    int word;
} MenuPoint;

typedef struct {
    MenuPoint start, end;
} MenuBounds;

typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) MenuRect;

void carinfo_more_draw_eu(int ot)
{
    MenuBounds first = { (MenuPoint) {{50, 32}}, (MenuPoint) {{589, 190}} };
    MenuRect second = ({
        MenuRect rect;
        rect.x0 = 546;
        rect.y0 = 217;
        rect.x1 = 617;
        rect.y1 = 255;
        rect;
    });

    second.y0 += 16;
    first.start.coords.y += 16;
    draw_logo(ot, 80, 64);
    car_preview_set_viewport(&first);
    car_preview_draw(0);
}
#endif
