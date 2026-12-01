/* Draws the "check grid" screen: one numbered row per grid position with the car starting there,
 * and the selected row's car turning beside the list. */
#include "car_preview.h"
#include "race_entry.h"

/* The row layout scroll_menu_draw fills. */
typedef struct {
    short scroll_off;
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
} MenuLayout;

#include "menu.h"

extern short g_gtmain_quick_menu_car_yaw;
extern signed char g_gtmain_quick_menu_show_car_flag;

void scroll_menu_draw(void *, void *, int, int, int, int, int, MenuLayout *);
void font_set_mode(int);
void font_set_face(int);
int menu_palette_color_gtmain(int, int);
void font_set_tint(int);
int menu_gray_color(int);
int menu_pulse_channel_gtmain(int, int);
int font_text_width_spaced_gtos_us(int, int, int);
int draw_spaced_text(int, int, int, int, int);
int car_name_by_index(int);

int race_grid_draw(int ot, int x, int y, int state, int bright)
{
    MenuLayout layout;
    char label[2] = { 0, 0 };
    struct RaceEntry *entry;
    int row;
    int car;
    int alpha;
    int selected;
    int color;
    int name;
    int indent;

    scroll_menu_draw((void *)(ot + 4), &g_gtmain_race_grid_menu_screen.menu, x + 32, y + 72, state, bright, 1, &layout);
    font_set_mode(0);
    font_set_face(2);
    for (row = 0; row < 6; row++) {
        label[0] = row + '1';
        alpha = layout.alpha[row];
        selected = row == g_gtmain_race_grid_menu_screen.menu.selected;
        font_set_tint(menu_palette_color_gtmain(6, alpha));
        color = menu_gray_color(alpha);
        if (selected) {
            font_set_tint(menu_palette_color_gtmain(6, menu_pulse_channel_gtmain(0, alpha)));
            color = menu_gray_color(menu_pulse_channel_gtmain(0, alpha));
        }
        indent = (font_text_width_spaced_gtos_us(2, (int)label, 0) >> 1) - 32;
        draw_spaced_text(ot, x - indent, layout.y[row], (int)label, 0);
        for (car = 0, entry = g_gtmain_race_entries; car < 6; car++, entry++) {
            if ((unsigned char)entry->grid_slot == row) {
                name = car_name_by_index((unsigned short)entry->id);
                font_set_tint(color);
                draw_spaced_text(ot, x + 48, layout.y[row], name, 0);
                if ((g_gtmain_quick_menu_show_car_flag == 1) & selected) {
                    draw_car_preview(ot + 8, x + 196, y + 136, g_gtmain_quick_menu_car_yaw, 520, car, 3, 2);
                }
                break;
            }
        }
    }
    return 0;
}
