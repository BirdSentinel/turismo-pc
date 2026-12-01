#ifdef VERSION_US
extern signed char g_gtos_lang_select_state_us[];
extern char g_gtos_title_tile_map_eu_or_exit_us[];

#include "menu_input.h"

extern struct InputState *g_gtos_us_active_input_state_ptr;

int menu_push_screen(int);
void menu_play_sfx(int);
void shell_xa_poll(void);

int language_select_update(void)
{
    struct InputState *input = g_gtos_us_active_input_state_ptr;
    int result;
    unsigned short buttons;

    shell_xa_poll();
    result = 0;
    if (input->active) {
        buttons = input->pressed | input->repeated;
        if (buttons & 0x6000) {
            menu_play_sfx(4);
            result = 3;
            menu_push_screen((int)g_gtos_title_tile_map_eu_or_exit_us);
        } else {
            if (buttons & 0x10) {
                menu_play_sfx(0);
                if (--g_gtos_lang_select_state_us[0] <= 0) {
                    g_gtos_lang_select_state_us[0] = 5;
                }
            }
            if (buttons & 0x40) {
                menu_play_sfx(0);
                if (++g_gtos_lang_select_state_us[0] >= 6) {
                    g_gtos_lang_select_state_us[0] = 1;
                }
            }
        }
    }
    return result;
}
#endif

#ifdef VERSION_US
typedef struct {
    unsigned short x, y;
} ScreenOffset;

typedef struct {
    short left, top, right, bottom;
} __attribute__((aligned(4))) DrawBounds;

extern signed char g_gtos_lang_select_state_us[];
extern ScreenOffset g_gtos_lang_cursor_offsets_us[];

void draw_menu_background(int, int, int, int, int, int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, DrawBounds *, unsigned int);

int language_select_draw_us(unsigned int *ot, int x, int y, int fb_y, int fade)
{
    unsigned int *layer = ot - 8;
    ScreenOffset *offset = &g_gtos_lang_cursor_offsets_us[g_gtos_lang_select_state_us[0]];
    DrawBounds rect;
    DrawBounds bounds;
    unsigned int color;
    int ink;

    bounds.left = offset->x + x - 2;
    bounds.top = offset->y + y - 2;
    bounds.right = offset->x + x + 105;
    color = ((fade >> 3) & 255) | (((unsigned int)fade << 6) & 0xff00) |
            (((fade >> 3) & 255) << 16) | 0x02000000;
    ink = fade >> 1;
    bounds.bottom = offset->y + y + 24;

    rect = bounds;
    add_rect_f4(layer, &rect, color);
    add_draw_mode(ot, 0x220);
    draw_menu_background((int)layer, x, y, ink, ink, ink);
    return 0;
}
#endif
