void pulse_box();
void car_preview_set_viewport();
int car_preview_draw();
void draw_logo();

typedef union MenuPoint {
    struct {
        short x;
        short y;
    } s;
    int word;
} MenuPoint;

typedef struct MenuBox {
    MenuPoint p0;
    MenuPoint p1;
} MenuBox;

typedef union MenuRect {
    struct {
        short x0;
        short y0;
        short x1;
        short y1;
    } s;
    int words[2];
} MenuRect;

void carinfo_more_draw(int ot)
{
    MenuBox rect1 = { (MenuPoint){{50, 32}}, (MenuPoint){{589, 190}} };
    MenuBox rect2, values;

    values.p0.s.x = 546;
    values.p0.s.y = 217;
    values.p1.s.x = 617;
    values.p1.s.y = 255;
    rect2 = values;

    draw_logo(ot, 80, 48);
    car_preview_set_viewport(&rect1);
    car_preview_draw(0);
    pulse_box(ot, &rect2, 0);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tcarinfo_more_draw_eu\ncarinfo_more_draw_eu = carinfo_more_draw\n");
#endif
