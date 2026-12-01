#ifdef VERSION_US
typedef union {
    struct {
        short x;
        short y;
    } s;
    int raw;
} ScreenPoint;

typedef struct {
    ScreenPoint tl;
    ScreenPoint br;
} ScreenBox;

typedef union {
    struct {
        short x1;
        short y1;
        short x2;
        short y2;
    } s;
    int raw[2];
} ScreenRect;

static inline ScreenRect make_screen_rect(short x1, short y1, short x2, short y2)
{
    ScreenRect rect;

    rect.s.x1 = x1;
    rect.s.y1 = y1;
    rect.s.x2 = x2;
    rect.s.y2 = y2;
    return rect;
}

void car_preview_set_viewport();
int car_preview_draw();
void draw_logo();

void carinfo_more_draw_us(int ot)
{
    ScreenBox box = { (ScreenPoint){ { 50, 32 } }, (ScreenPoint){ { 589, 190 } } };
    ScreenRect rect = make_screen_rect(546, 217, 617, 255);

    draw_logo(ot, 0x50, 0x30);
    car_preview_set_viewport(&box);
    car_preview_draw(0);
}
asm("\t.globl\tcarinfo_more_draw_eu\ncarinfo_more_draw_eu = carinfo_more_draw_us\n");
#endif
