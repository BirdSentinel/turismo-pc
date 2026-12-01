#include "gt_screen_descriptor.h"
#include "player_pad.h"
struct CommandInput {
    char active;
    char pad;
    unsigned short selection[2];
    unsigned short pressed;
};
struct MenuSelection {
    unsigned char value;
    char pad;
    unsigned char capped;
    int item;
};
struct MenuScreen {
    int flags;
    char *title;
    int (*update)();
    int (*draw)();
    int (*init)();
    int (*resume)();
    int screen_id;
};
struct PartRow {
    unsigned short part;
    unsigned char row_tail_padding[6];
};
typedef struct {
    char count;
    char before_cursor_padding[0xc];
    char cursor;
    char prev_cursor;
} MenuCursor;


extern char *g_gtmain_menu_runner_ptr;
extern int g_gtmain_tune_submenu_state;
extern char g_gtmain_tune_part_preview_style[];
extern int *g_gtmain_tune_part_desc_ptrs;
extern struct PartRow g_gtmain_tune_part_rows[];
extern unsigned char g_gtmain_tune_part_category_id;
extern struct GTScreenDescriptor tune_setup_screen;
struct PartLabel {
    short part;
    char *label;
};
struct PartLabelLink {
    int item;
    struct PartLabel *slot;
};
extern struct PartLabel *k_gtmain_tune_suspension_opt_tables[], *k_gtmain_tune_engine_opt_tables[], *k_gtmain_tune_drivetrain_opt_tables[], *k_gtmain_tune_aspiration_opt_tables[];
extern unsigned char k_gtmain_tune_suspension_cat_ids[], k_gtmain_tune_engine_cat_ids[], k_gtmain_tune_drivetrain_cat_ids[], k_gtmain_tune_aspiration_cat_ids[];

struct TuneSpriteEntry {
    int f0;
    int f4;
    int f8;
    int fc;
};
typedef struct {
    unsigned char f0;
    unsigned char f1;
    unsigned char mid_padding[6];
    int w8;
    int wc;
} TuneMenuSpriteInfo;
struct TuneCursorHeader {
    unsigned int w0;
    unsigned char *order;
    void *icons;
    unsigned int wc;
    unsigned int w10;
};
struct TuneGroupMenu {
    int count;
    void *links;
    char *title;
    char *front_label;
    char *rear_label;
    unsigned int flags;
};
struct TunePartListMenu {
    unsigned char b0, b1, b2, b3;
    void *options;
    unsigned int w8;
    unsigned int wc;
};

#if defined(VERSION_US) || defined(VERSION_EU)
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_tune_empty[4];
#else
char g_tune_empty[4] = "";
#endif
#else
extern char g_tune_empty[4];
#endif
extern struct TuneSpriteEntry g_gtmain_tuning_digit_and_cursor_sprites[];
extern struct PartLabelLink g_gtmain_tune_suspension_links[], g_gtmain_tune_engine_links[], g_gtmain_tune_drivetrain_links[], g_gtmain_tune_aspiration_links[];
extern struct PartLabel g_gtmain_tune_tire_options[];

extern char g_tune_txt_80076480[];
extern char g_tune_txt_80076490[];
extern char g_tune_txt_800764D0[];
extern char g_tune_txt_800764DC[];
extern char g_tune_txt_800764EC[];
extern char g_tune_txt_800764FC[];
extern char g_tune_txt_8007650C[];
extern char g_tune_txt_8007651C[];
extern char g_tune_txt_8007652C[];
extern char g_tune_txt_80076538[];
extern char g_tune_txt_80076544[];
extern char g_tune_txt_80076550[];
extern char g_tune_txt_80076560[];
extern char g_tune_txt_80076574[];
extern char g_tune_txt_800765B4[];
extern char g_tune_txt_800766D0[];
extern char g_tune_txt_800766D8[];
extern char g_tune_txt_800766E0[];
extern char g_tune_txt_800766E8[];
extern char g_tune_txt_800766F4[];
extern char g_tune_txt_80076700[];
extern char g_tune_txt_8007670C[];
extern char g_tune_txt_80076718[];
extern char g_tune_txt_80076724[];
extern char g_tune_txt_80076730[];
extern char g_tune_txt_8007673C[];
extern char g_tune_txt_80076744[];
extern char g_tune_txt_80076750[];
extern char g_tune_txt_80076760[];
extern char g_tune_txt_8007681C[];
extern char g_tune_txt_80076828[];
extern char g_tune_txt_80076868[];
extern char g_tune_txt_80076878[];
extern char g_tune_txt_80076888[];
extern char g_tune_txt_80076894[];
extern char g_tune_txt_800768A0[];
extern char g_tune_txt_800768B0[];
extern char g_tune_txt_800768C0[];
extern char g_tune_txt_800768CC[];
extern char g_tune_txt_800768D4[];
extern char g_tune_txt_800768E4[];
extern char g_tune_txt_800768F4[];
extern char g_tune_txt_80076914[];
extern char g_tune_txt_80076920[];
extern char g_tune_txt_8007692C[];
extern char g_tune_txt_80076934[];
extern char g_tune_txt_80076940[];
extern char g_tune_txt_80076950[];
extern char g_tune_txt_8007695C[];
extern char g_tune_txt_80076964[];
extern char g_tune_txt_80076974[];
extern char g_tune_txt_80076984[];
extern char g_tune_txt_80076994[];
extern char g_tune_txt_800769A0[];
extern char g_tune_txt_800769A8[];
extern char g_tune_txt_800769B8[];
extern char g_tune_txt_80076F70[];
extern char g_tune_txt_80076F7C[];
extern char g_tune_txt_80076F94[];
extern char g_tune_txt_80076FA0[];

extern TuneMenuSpriteInfo g_gtmain_tune_part_preview_sprites[12];
extern unsigned char g_tune_cursor_order[12];
extern struct TuneCursorHeader g_gtmain_change_parts_group_cursor;
extern struct TuneGroupMenu g_tune_group_0;
extern char *g_tune_help_0[6];
extern struct TuneGroupMenu g_tune_group_1;
extern char *g_tune_help_1[3];
extern struct TuneGroupMenu g_tune_group_2;
extern char *g_tune_help_2[4];
extern struct TuneGroupMenu g_tune_group_3;
extern char *g_tune_help_3[2];
extern char **k_gtmain_tune_group_help_tables[4];
extern char *g_tune_desc_0[9];
extern char *g_tune_desc_1[2];
extern char *g_tune_desc_2[2];
extern char *g_tune_desc_3[4];
extern char *g_tune_desc_4[4];
extern char *g_tune_desc_5[4];
extern char *g_tune_desc_6[2];
extern char *g_tune_desc_7[5];
extern char *g_tune_desc_8[4];
extern char *g_tune_desc_9[4];
extern char *g_tune_desc_10[4];
extern char *g_tune_desc_11[4];
extern char *g_tune_desc_12[2];
extern char *g_tune_desc_13[4];
extern char *g_tune_desc_14[3];
extern unsigned char k_gtmain_tune_suspension_opt_counts[8];
extern unsigned char k_gtmain_tune_engine_opt_counts[4];
extern unsigned char k_gtmain_tune_drivetrain_opt_counts[4];
extern unsigned char k_gtmain_tune_aspiration_opt_counts[4];
extern int *k_gtmain_tune_suspension_desc_tables[6];
extern int *k_gtmain_tune_engine_desc_tables[3];
extern int *k_gtmain_tune_drivetrain_desc_tables[4];
extern int *k_gtmain_tune_aspiration_desc_tables[2];
extern struct TunePartListMenu g_gtmain_tune_part_list_menu;
extern char *k_gtmain_tune_suspension_part_titles[6];
extern char *k_gtmain_tune_engine_part_titles[3];
extern char *k_gtmain_tune_drivetrain_part_titles[4];
extern char *k_gtmain_tune_aspiration_part_titles[2];
extern unsigned char k_gtmain_tune_suspension_icon_ids[8];
extern unsigned char k_gtmain_tune_engine_icon_ids[4];
extern unsigned char k_gtmain_tune_drivetrain_icon_ids[4];
extern unsigned char k_gtmain_tune_aspiration_icon_ids[4];

extern void tune_part_groups_refresh(void), menu_bgm_poll(void);
extern void menu_set_fade_speed(int), menu_play_sfx_gtmain(int);
extern void menu_stack_replace(int);
extern int menu_stack_push(int);
extern void setup_page_reset(int);
extern int tune_icon_menu_input(MenuCursor *, PadState *);
struct SetupPage;
extern int setup_page_select(struct SetupPage *, PadState *);
extern int tune_group_menu(int);
extern void tune_populate_part_slots();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_tune_change_parts_title[];
#else
extern char k_gtmain_jp_change_parts_title[];
#endif

int tune_part_list_input(void);
int tune_part_list_draw(int, int, int, int, int);
int tune_part_list_init(void);
int menu_screen_noop(void);

struct MenuScreen g_gtmain_part_list_screen_desc = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_tune_change_parts_title,
#else
    k_gtmain_jp_change_parts_title,
#endif
    tune_part_list_input,
    tune_part_list_draw,
    tune_part_list_init,
    menu_screen_noop,
    10,
};
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_pitmenu_locale_text_bank[], g_gtmain_str_skip_qualify_prompt[];
#define DETAILS_TITLE g_gtmain_pitmenu_locale_text_bank
#else
extern char k_gtmain_jp_qualify_entry_title[];
#define DETAILS_TITLE k_gtmain_jp_qualify_entry_title
#endif
int tune_details_init(void);
int tune_details_input(void);
int tune_details_draw(int, int, int, int, int);
static struct MenuScreen tune_details_screen = {
    0x200, DETAILS_TITLE, tune_details_input, tune_details_draw, tune_details_init, menu_screen_noop, 23,
};
asm("\t.globl g_gtmain_entry_grid_screen_desc\ng_gtmain_entry_grid_screen_desc = tune_details_screen\n"
    "\t.globl g_gtmain_entry_grid_title_ptr\ng_gtmain_entry_grid_title_ptr = tune_details_screen + 4\n");
#if defined(VERSION_US) || defined(VERSION_EU)
char *k_gtmain_drivetrain_label_table[5] = {
    g_gtmain_str_skip_qualify_prompt + 0x34, g_gtmain_str_skip_qualify_prompt + 0x3a, g_gtmain_str_skip_qualify_prompt + 0x40,
    g_gtmain_str_skip_qualify_prompt + 0x44, g_gtmain_str_skip_qualify_prompt + 0x4b,
};
#else
extern char k_gtmain_str_drivetrain_fr[], k_gtmain_str_drivetrain_ff[], k_gtmain_str_drivetrain_4wd[], k_gtmain_str_drivetrain_mr[], k_gtmain_str_drivetrain_rr[];
char *k_gtmain_drivetrain_label_table[5] = { k_gtmain_str_drivetrain_fr, k_gtmain_str_drivetrain_ff, k_gtmain_str_drivetrain_4wd, k_gtmain_str_drivetrain_mr, k_gtmain_str_drivetrain_rr };
#endif
int tune_part_summary_input(void)
{
    struct CommandInput *input = (struct CommandInput *)g_gtmain_menu_runner_ptr;
    int result = 0;
    int index;
    int ret;
    int item;
    unsigned char value;
    unsigned char extra;
    unsigned char style;
    struct MenuSelection *menu;
    char *state;
    char *kind;

    tune_part_groups_refresh();
    menu_bgm_poll();
    menu = (struct MenuSelection *)&g_gtmain_tune_part_list_menu;
    if (input->active) {
        state = (char *)&g_gtmain_tune_submenu_state;
        if (!*state) {
            menu_set_fade_speed(0);
            switch (tune_icon_menu_input((MenuCursor *)&g_gtmain_change_parts_group_cursor, (PadState *)input->selection)) {
            case -2:
                menu_play_sfx_gtmain(2);
                result = 1;
                break;
            case -1:
                if (input->pressed & 0x400) {
                    menu_play_sfx_gtmain(1);
                    result = 5;
                    menu_stack_replace((int)&tune_setup_screen);
                    *state = 0;
                    break;
                }
                if (!(input->pressed & 0x20))
                    break;
                /* fall through */
            default:
                menu_play_sfx_gtmain(5);
                setup_page_reset(tune_group_menu(*((char *)&g_gtmain_change_parts_group_cursor + 13)));
                *(char *)&g_gtmain_tune_submenu_state = 1;
                break;
            }
        } else {
            menu_set_fade_speed(1);
            kind = (char *)&g_gtmain_change_parts_group_cursor + 13;
            switch (ret = setup_page_select(
                        (struct SetupPage *)tune_group_menu(*kind),
                        (PadState *)input->selection)) {
            case -2:
                goto back;
            case -1:
                if (input->pressed & 0x400) {
                    menu_play_sfx_gtmain(1);
                    result = 5;
                    menu_stack_replace((int)&tune_setup_screen);
                    *state = 0;
                } else if (input->pressed & 0x80) {
                back:
                    menu_play_sfx_gtmain(3);
                    *(char *)&g_gtmain_tune_submenu_state = 0;
                }
                break;
            default:
                index = ret;
                switch (*kind) {
                case 0:
                    g_gtmain_part_list_screen_desc.title = k_gtmain_tune_suspension_part_titles[index];
                    item = ((int *)k_gtmain_tune_suspension_opt_tables)[index];
                    g_gtmain_tune_part_desc_ptrs = k_gtmain_tune_suspension_desc_tables[index];
                    style = k_gtmain_tune_suspension_icon_ids[index];
                    value = k_gtmain_tune_suspension_opt_counts[index];
                    g_gtmain_tune_part_preview_style[0] = style;
                    extra = k_gtmain_tune_suspension_cat_ids[index];
                    break;
                case 1:
                    g_gtmain_part_list_screen_desc.title = k_gtmain_tune_engine_part_titles[index];
                    item = ((int *)k_gtmain_tune_engine_opt_tables)[index];
                    g_gtmain_tune_part_desc_ptrs = k_gtmain_tune_engine_desc_tables[index];
                    style = k_gtmain_tune_engine_icon_ids[index];
                    value = k_gtmain_tune_engine_opt_counts[index];
                    g_gtmain_tune_part_preview_style[0] = style;
                    extra = k_gtmain_tune_engine_cat_ids[index];
                    break;
                case 2:
                    g_gtmain_part_list_screen_desc.title = k_gtmain_tune_drivetrain_part_titles[index];
                    item = ((int *)k_gtmain_tune_drivetrain_opt_tables)[index];
                    g_gtmain_tune_part_desc_ptrs = k_gtmain_tune_drivetrain_desc_tables[index];
                    style = k_gtmain_tune_drivetrain_icon_ids[index];
                    value = k_gtmain_tune_drivetrain_opt_counts[index];
                    g_gtmain_tune_part_preview_style[0] = style;
                    extra = k_gtmain_tune_drivetrain_cat_ids[index];
                    break;
                default:
                    g_gtmain_part_list_screen_desc.title = k_gtmain_tune_aspiration_part_titles[index];
                    item = ((int *)k_gtmain_tune_aspiration_opt_tables)[index];
                    g_gtmain_tune_part_desc_ptrs = k_gtmain_tune_aspiration_desc_tables[index];
                    style = k_gtmain_tune_aspiration_icon_ids[index];
                    value = k_gtmain_tune_aspiration_opt_counts[index];
                    g_gtmain_tune_part_preview_style[0] = style;
                    extra = k_gtmain_tune_aspiration_cat_ids[index];
                    break;
                }
                tune_populate_part_slots(item, g_gtmain_tune_part_rows, value, extra);
                g_gtmain_tune_part_category_id = extra;
                menu->item = item;
                menu->value = value;
                menu->capped = value;
                menu_play_sfx_gtmain(4);
                result = 3;
                menu_stack_push((int)&g_gtmain_part_list_screen_desc);
                break;
            }
        }
    }
    return result;
}

