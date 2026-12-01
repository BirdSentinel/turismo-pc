#include "player_pad.h"

#ifdef VERSION_US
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
extern char *g_gtmain_us_menu_command_input_ptr;
extern char g_gtmain_us_tune_sub_active[];
extern int g_gtmain_us_tune_selection_state;
extern unsigned char k_gtmain_us_tune_susp_counts[8], k_gtmain_us_tune_eng_counts[4], k_gtmain_us_tune_aero_counts[4];
extern int g_gtmain_us_tune_susp_settings[6], g_gtmain_us_tune_eng_settings[2], g_gtmain_us_tune_aero_settings[1];
extern char *g_gtmain_us_tune_susp_titles[6], *g_gtmain_championship_bonus_str[2], *g_gtmain_us_tune_aero_titles[1];
extern int g_gtmain_us_tune_susp_descs[6], g_gtmain_us_tune_eng_descs[2], g_gtmain_us_tune_aero_descs[1];
extern unsigned char k_gtmain_us_tune_susp_styles[8], k_gtmain_us_tune_eng_styles[4], g_gtmain_max_speed_challenge_str[4];
extern char g_gtmain_us_tune_category_cursor[];
extern char g_gtmain_us_tune_category_index[];
struct MenuScreen {
    int flags;
    char *title;
    int (*update)();
    int (*draw)();
    int (*init)();
    int (*resume)();
    int screen_id;
};
extern char g_gtmain_str_tune_setup_title[];
int tune_setting_input();
int tune_setting_draw();
int tune_setting_init();
int menu_screen_noop();
struct MenuScreen g_gtmain_str_max_power = {
    0x200,
    g_gtmain_str_tune_setup_title,
    tune_setting_input,
    tune_setting_draw,
    tune_setting_init,
    menu_screen_noop,
    9,
};
extern char g_gtmain_btn_label_l1[28];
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

int tune_setup_input_us(void)
{
    struct CommandInput *input = (struct CommandInput *)g_gtmain_us_menu_command_input_ptr;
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
    menu = (struct MenuSelection *)&g_gtmain_us_tune_selection_state;
    if (input->active) {
        state = (struct MenuState *)&g_gtmain_us_tune_sub_active;
        if (!state->active) {
            menu_set_fade_speed(0);
            switch (tune_icon_menu_input((MenuCursor *)g_gtmain_us_tune_category_cursor, (PadState *)input->selection)) {
            case -2:
                menu_play_sfx_gtmain(2);
                result = 1;
                break;
            case -1:
                if (input->pressed & 0x800) {
                    menu_play_sfx_gtmain(1);
                    result = 6;
                    menu_stack_replace((int)g_gtmain_btn_label_l1);
                    state->active = 0;
                    break;
                }
                if (!(input->pressed & 0x20))
                    break;
                /* fall through */
            default:
                menu_play_sfx_gtmain(5);
                setup_page_reset(tune_setup_page(*(char *)&g_gtmain_us_tune_category_index));
                ((struct MenuState *)&g_gtmain_us_tune_sub_active)->active = 1;
                break;
            }
        } else {
            menu_set_fade_speed(1);
            kind = (char *)&g_gtmain_us_tune_category_index;
            index = setup_page_select((struct SetupPage *)tune_setup_page(*kind), (PadState *)input->selection);
            switch (index) {
            case -2:
                goto back;
            case -1:
                if (input->pressed & 0x800) {
                    menu_play_sfx_gtmain(1);
                    result = 6;
                    menu_stack_replace((int)g_gtmain_btn_label_l1);
                    state->active = 0;
                } else if (input->pressed & 0x80) {
                back:
                    menu_play_sfx_gtmain(3);
                    ((struct MenuState *)&g_gtmain_us_tune_sub_active)->active = 0;
                }
                break;
            default:
                switch (*kind) {
                case 0:
                    g_gtmain_str_max_power.title = g_gtmain_us_tune_susp_titles[index];
                    item = g_gtmain_us_tune_susp_settings[index];
                    ((struct MenuState *)&g_gtmain_us_tune_sub_active)->details = g_gtmain_us_tune_susp_descs[index];
                    style = k_gtmain_us_tune_susp_styles[index];
                    value = k_gtmain_us_tune_susp_counts[index];
                    break;
                case 1:
                    g_gtmain_str_max_power.title = g_gtmain_championship_bonus_str[index];
                    item = g_gtmain_us_tune_eng_settings[index];
                    ((struct MenuState *)&g_gtmain_us_tune_sub_active)->details = g_gtmain_us_tune_eng_descs[index];
                    style = k_gtmain_us_tune_eng_styles[index];
                    value = k_gtmain_us_tune_eng_counts[index];
                    break;
                case 2:
                default:
                    g_gtmain_str_max_power.title = g_gtmain_us_tune_aero_titles[index];
                    item = g_gtmain_us_tune_aero_settings[index];
                    ((struct MenuState *)&g_gtmain_us_tune_sub_active)->details = g_gtmain_us_tune_aero_descs[index];
                    style = g_gtmain_max_speed_challenge_str[index];
                    value = k_gtmain_us_tune_aero_counts[index];
                    break;
                }
                ((struct MenuState *)&g_gtmain_us_tune_sub_active)->style = style;
                menu->item = item;
                menu->value = value;
                if (value > 2)
                    value = 2;
                menu->capped = value;
                ((struct MenuState *)&g_gtmain_us_tune_sub_active)->selection = index;
                result = 3;
                tune_setting_read(*(char *)&g_gtmain_us_tune_category_index, index);
                menu_play_sfx_gtmain(4);
                menu_stack_push((int)&g_gtmain_str_max_power);
                break;
            }
        }
    }
    return result;
}
#endif
