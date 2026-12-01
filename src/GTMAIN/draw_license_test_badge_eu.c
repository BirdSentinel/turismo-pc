#ifdef VERSION_EU
typedef struct { short x, y, w, h; } __attribute__((aligned(4))) Rect;
typedef struct { unsigned char data[16]; } Icon;
extern Icon k_gtmain_license_tier_icons[];
extern unsigned char *license_group_ranks(void);
extern void draw_sprite(Icon *, void *, int, int, int);
extern void draw_rect_outline(void *, Rect *, int);
extern int menu_gray_color(int);
extern int font_set_tint(int);
extern int font_set_face(int);
extern void font_set_mode(int);
extern int font_string_width(int, const char *);
extern int font_print_string(void *, int, int, const char *);

void draw_license_test_badge_eu(void *draw, int x, int y, int style, int index)
{
    char text[8];
    Rect bounds;
    int shade;
    int icon;
    Icon *icons;


    text[0] = 0;
    text[1] = 0;
    icon = license_group_ranks()[index];
    icons = k_gtmain_license_tier_icons;
    draw_sprite(&icons[icon], draw, x - 8, y + 10, style);
    {
        short left = x - 9, top = y + 9, right = x + 8, bottom = y + 26;
        Rect rect = { left, top, right, bottom };
        bounds = rect;
    }
    shade = (style >> 2) & 0xff;
    draw_rect_outline(draw, &bounds, shade | (shade << 8) | (shade << 16));
    font_set_tint(menu_gray_color(style >> 1));
    font_set_face(1);
    font_set_mode(0);
    text[0] = index + '1';
    font_print_string(draw, x - (font_string_width(2, text) >> 1), y, text);
}
#endif
