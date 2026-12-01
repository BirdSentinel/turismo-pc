struct Selection {
    unsigned char flags;
    int value;
};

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

struct MenuLayout {
    short scroll_off;
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
};

extern struct MenuState g_gtos_setting_list_menu_state;
extern struct Selection *g_gtos_setting_menu_entries;
extern signed char *g_gtos_setting_entry_flags;
void scroll_menu_draw();
void setting_list_draw_status();
void setting_list_draw_row();
void font_set_code();

void setting_load_list_draw(char *ot, int x, int y, int state, int bright)
{
    struct MenuLayout layout;
    int row;
    signed char *idx;

    scroll_menu_draw(ot, &g_gtos_setting_list_menu_state, x + 160, y + 59, state, bright, 1, &layout);
    font_set_code(2);
    row = 0;
    idx = layout.idx;
    for (;;) {
        int selected;
        if (*idx < 0)
            break;
        if (*idx == g_gtos_setting_list_menu_state.cursor) {
            selected = 1;
            setting_list_draw_status(ot, x + 160, y + 192, g_gtos_setting_entry_flags[*idx]);
        } else {
            selected = 0;
        }
        setting_list_draw_row(ot, layout.x[row], layout.y[row], layout.alpha[row],
                      g_gtos_setting_menu_entries[*idx].value, g_gtos_setting_entry_flags[*idx], selected, 0);
        row++;
        idx++;
    }
}
