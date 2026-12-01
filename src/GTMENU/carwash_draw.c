extern int g_gtmenu_carwash_active_flag;
int garage_get_car();
int garage_get_current_car();
int darken_box();
void pulse_box();
void car_preview_set_viewport();
int car_preview_draw();

typedef union {
    struct { short x, y; } coords;
    int word;
} MenuPoint;

typedef struct {
    MenuPoint start, end;
} MenuBounds;

void carwash_draw(int ot)
{
    MenuBounds first = { (MenuPoint) {{50, 70}}, (MenuPoint) {{421, 366}} };
    MenuBounds second, secondValues;
    int v5, v6;
    int flag;

    secondValues.start.coords.x = 486;
#ifdef VERSION_EU
    secondValues.start.coords.y = 242;
#else
    secondValues.start.coords.y = 226;
#endif
    secondValues.end.coords.x = 616;
#ifdef VERSION_EU
    secondValues.end.coords.y = 372;
#else
    secondValues.end.coords.y = 356;
#endif
    flag = *(char *)&g_gtmenu_carwash_active_flag;
    second = secondValues;
    if (flag != 0) {
        car_preview_set_viewport(&first);
        car_preview_draw(0);
    }
    v5 = ot;
    if (garage_get_current_car() >= 0) {
        v6 = garage_get_current_car();
        v5 = ot;
        if (*(unsigned short *)(garage_get_car(v6) + 0x5a) == 0) {
            darken_box(v5, &second, 0x60);
            return;
        }
        pulse_box(v5, &second, 0);
    } else {
        darken_box(v5, &second, 0x60);
        return;
    }
}
