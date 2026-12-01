struct MenuLayout {
    short scroll;
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
};

struct Selection {
    unsigned char flags;
    int value;
};

int pack_gray_rgb(int);
void scroll_menu_draw(int, void *, int, int, int, int, int, int);
void setting_list_draw_status(int, int, int, int);
void setting_list_draw_row(int, int, int, int, int, int, int, int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(int);

#ifdef VERSION_US
extern int g_gtos_setting_list_menu_us;
extern int g_gtos_setting_list_entries_us;
extern int g_gtos_setting_compat_flags_us;

void mc_setting_list_draw_us(int ot, int x, int y, int state, int brightness)
{
    struct MenuLayout layout;
    int i;
    int index;
    signed char *item;

    scroll_menu_draw(ot, &g_gtos_setting_list_menu_us, x + 160, y + 59, state, brightness, 1, (int)&layout);
    font_set_code(2);
    i = 0;
    item = layout.idx;
    for (;;) {
        int selected;
        index = *item;
        if (index < 0)
            break;
        if (index == ((signed char *)&g_gtos_setting_list_menu_us)[1]) {
            selected = 1;
            font_set_code(2);
            bmp_font_select(2);
            bmp_font_set_color(pack_gray_rgb(brightness >> 1));
            setting_list_draw_status(ot, x + 160, y + 192, ((signed char *)g_gtos_setting_compat_flags_us)[*item]);
        } else {
            selected = 0;
        }
        setting_list_draw_row(ot, layout.x[i], layout.y[i], layout.alpha[i],
                      ((struct Selection *)g_gtos_setting_list_entries_us)[*item].value, ((signed char *)g_gtos_setting_compat_flags_us)[*item], selected, 0);
        i++;
        item++;
    }
}
#endif

#ifdef VERSION_EU
struct MenuState {
    signed char count;
    signed char cursor;
    signed char visibleCount;
    signed char extraY;
    struct Selection *entries;
    unsigned char flags;
    signed char itemHeight;
    signed char fieldA;
    signed char fieldB;
    signed char previousCursor;
    signed char scrollDirection;
    signed char scrollTicks;
};

extern struct MenuState g_gtos_setting_list_menu_eu;
extern struct Selection *g_gtos_setting_list_entries_eu;
extern signed char *g_gtos_setting_compat_flags_eu;

void mc_setting_list_draw_eu(int ot, int x, int y, int state, int brightness)
{
    struct MenuLayout layout;
    int i;
    signed char *item;

    scroll_menu_draw(ot, &g_gtos_setting_list_menu_eu, x + 160, y + 59, state, brightness, 1, (int)&layout);
    font_set_code(2);
    i = 0;
    item = layout.idx;
    for (;;) {
        int selected;
        if (*item < 0)
            break;
        if (*item == g_gtos_setting_list_menu_eu.cursor) {
            selected = 1;
            font_set_code(2);
            bmp_font_select(2);
            bmp_font_set_color(pack_gray_rgb(brightness >> 1));
            setting_list_draw_status(ot, x + 160, y + 192, g_gtos_setting_compat_flags_eu[*item]);
        } else {
            selected = 0;
        }
        setting_list_draw_row(ot, layout.x[i], layout.y[i], layout.alpha[i],
                      g_gtos_setting_list_entries_eu[*item].value, g_gtos_setting_compat_flags_eu[*item], selected, 0);
        i++;
        item++;
    }
}
#endif
