#include "player_pad.h"

#ifndef VERSION_US
struct CommandInput {
    char active;
    char pad;
    unsigned short selection[2];
    unsigned short pressed;
};
struct MenuSelection {
    unsigned char value;
    int item;
    unsigned char capped;
};
struct MenuState {
    char active;
    unsigned char style;
    int details;
    char pad[105];
    char selection;
};
extern char *g_gtmain_menu_runner_ptr;
extern int g_gtmain_tune_submenu_state;
extern int g_gtmain_active_slider_menu;
extern unsigned char k_gtmain_setup_suspension_slider_counts[8], k_gtmain_setup_engine_slider_counts[4], k_gtmain_setup_aero_slider_counts[4];
extern int k_gtmain_setup_suspension_slider_ptrs[6], k_gtmain_setup_engine_slider_ptrs[2], k_gtmain_setup_aero_slider_ptrs[1];
extern char *k_gtmain_setup_suspension_titles[6], *k_gtmain_setup_engine_titles[2], *k_gtmain_setup_aero_titles[1];
extern int k_gtmain_setup_suspension_descs[6], k_gtmain_setup_engine_descs[2], k_gtmain_setup_aero_descs[1];
extern unsigned char k_gtmain_setup_suspension_diagram_styles[8], k_gtmain_setup_engine_diagram_styles[4], k_gtmain_setup_aero_diagram_styles[4];
extern char g_gtmain_setup_category_cursor[];
extern int g_gtmain_setup_selected_category;
struct MenuScreen {
    int flags;
    char *title;
    int (*update)();
    int (*draw)();
    int (*init)();
    int (*resume)();
    int screen_id;
};
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_tune_setup_title[];
#else
extern char k_gtmain_jp_tune_setup_title[];
#endif
int tune_setting_input();
int tune_setting_draw();
int tune_setting_init();
int menu_screen_noop();
struct MenuScreen g_gtmain_setup_slider_screen_desc = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_tune_setup_title,
#else
    k_gtmain_jp_tune_setup_title,
#endif
    tune_setting_input,
    tune_setting_draw,
    tune_setting_init,
    menu_screen_noop,
    9,
};
extern char g_gtmain_change_parts_screen_desc[28];
extern void setup_load_all_pages(void), menu_bgm_poll(void);
extern void menu_set_fade_speed(int), menu_play_sfx_gtmain(int);
extern void menu_stack_replace(int);
extern int menu_stack_push(int);
extern int tune_setting_read(int, int);
extern void setup_page_reset(int);
typedef struct {
    char count;
    char before_cursor_padding[0xc];
    char cursor;
    char prev_cursor;
} MenuCursor;


extern int tune_icon_menu_input(MenuCursor *, PadState *);
struct SetupPage;
extern int setup_page_select(struct SetupPage *, PadState *);
extern int tune_setup_page(int);

int tune_setup_input(void)
{
    struct CommandInput *input = (struct CommandInput *)g_gtmain_menu_runner_ptr;
    int result = 0;
    int index;
    int item;
    int value;
    unsigned char style;

    struct MenuSelection *menu;
    struct MenuState *state;
    char *kind;

    setup_load_all_pages();
    menu_bgm_poll();
    menu = (struct MenuSelection *)&g_gtmain_active_slider_menu;
    if (input->active) {
        state = (struct MenuState *)&g_gtmain_tune_submenu_state;
        if (!state->active) {
            menu_set_fade_speed(0);
            switch (tune_icon_menu_input((MenuCursor *)g_gtmain_setup_category_cursor, (PadState *)input->selection)) {
            case -2:
                menu_play_sfx_gtmain(2);
                result = 1;
                break;
            case -1:
                if (input->pressed & 0x800) {
                    menu_play_sfx_gtmain(1);
                    result = 6;
                    menu_stack_replace((int)g_gtmain_change_parts_screen_desc);
                    state->active = 0;
                    break;
                }
                if (!(input->pressed & 0x20))
                    break;
                /* fall through */
            default:
                menu_play_sfx_gtmain(5);
                setup_page_reset(tune_setup_page(*(char *)&g_gtmain_setup_selected_category));
                ((struct MenuState *)&g_gtmain_tune_submenu_state)->active = 1;
                break;
            }
        } else {
            menu_set_fade_speed(1);
            kind = (char *)&g_gtmain_setup_selected_category;
            index = setup_page_select((struct SetupPage *)tune_setup_page(*kind), (PadState *)input->selection);
            switch (index) {
            case -2:
                goto back;
            case -1:
                if (input->pressed & 0x800) {
                    menu_play_sfx_gtmain(1);
                    result = 6;
                    menu_stack_replace((int)g_gtmain_change_parts_screen_desc);
                    state->active = 0;
                } else if (input->pressed & 0x80) {
                back:
                    menu_play_sfx_gtmain(3);
                    ((struct MenuState *)&g_gtmain_tune_submenu_state)->active = 0;
                }
                break;
            default:
                switch (*kind) {
                case 0:
                    g_gtmain_setup_slider_screen_desc.title = k_gtmain_setup_suspension_titles[index];
                    item = k_gtmain_setup_suspension_slider_ptrs[index];
                    ((struct MenuState *)&g_gtmain_tune_submenu_state)->details = k_gtmain_setup_suspension_descs[index];
                    style = k_gtmain_setup_suspension_diagram_styles[index];
                    value = k_gtmain_setup_suspension_slider_counts[index];
                    break;
                case 1:
                    g_gtmain_setup_slider_screen_desc.title = k_gtmain_setup_engine_titles[index];
                    item = k_gtmain_setup_engine_slider_ptrs[index];
                    ((struct MenuState *)&g_gtmain_tune_submenu_state)->details = k_gtmain_setup_engine_descs[index];
                    style = k_gtmain_setup_engine_diagram_styles[index];
                    value = k_gtmain_setup_engine_slider_counts[index];
                    break;
                case 2:
                default:
                    g_gtmain_setup_slider_screen_desc.title = k_gtmain_setup_aero_titles[index];
                    item = k_gtmain_setup_aero_slider_ptrs[index];
                    ((struct MenuState *)&g_gtmain_tune_submenu_state)->details = k_gtmain_setup_aero_descs[index];
                    style = k_gtmain_setup_aero_diagram_styles[index];
                    value = k_gtmain_setup_aero_slider_counts[index];
                    break;
                }
                ((struct MenuState *)&g_gtmain_tune_submenu_state)->style = style;
                menu->item = item;
                menu->value = value;
                if (value > 2)
                    value = 2;
                menu->capped = value;
                ((struct MenuState *)&g_gtmain_tune_submenu_state)->selection = index;
                result = 3;
                tune_setting_read(*(char *)&g_gtmain_setup_selected_category, index);
                menu_play_sfx_gtmain(4);
                menu_stack_push((int)&g_gtmain_setup_slider_screen_desc);
                break;
            }
        }
    }
    return result;
}
#ifndef VERSION_EU
char g_gtmain_change_parts_screen_desc[28] = {
    0x00, 0x00, 0x00, 0x00, 0x98, 0x22, 0x09, 0x80, 0xac, 0x4b, 0x04, 0x80, 0x8c, 0x4f, 0x04, 0x80,
    0x28, 0x52, 0x04, 0x80, 0x8c, 0x55, 0x03, 0x80, 0x0a, 0x00, 0x00, 0x00,
};
#endif
#endif
