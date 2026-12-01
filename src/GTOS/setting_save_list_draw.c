/* The setting save list on the memory-card screen: the count of free files,
   the delete-mode prompt and one row per setting file. */
#include "menu_context.h"
#include "setting.h"
#include "scroll_menu.h"

/* The rows scroll_menu_draw records: idx ends at -1. */
struct MenuLayout {
    short scroll_off;
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
};

#ifdef VERSION_US
#define g_gtos_setting_list_menu_state g_gtos_setting_list_menu_us
#define g_gtos_setting_new_slot_idx g_gtos_setting_new_slot_idx_us
#define g_gtos_setting_menu_entries g_gtos_setting_list_entries_us
#define g_gtos_setting_entry_flags g_gtos_setting_compat_flags_us
#define g_gtos_setting_ui_flags g_gtos_setting_list_ops_us
#define g_gtos_setting_delete_mode g_gtos_setting_delete_mode_us
#elif defined(VERSION_EU)
#define g_gtos_setting_list_menu_state g_gtos_setting_list_menu_eu
#define g_gtos_setting_new_slot_idx g_gtos_setting_new_slot_idx_eu
#define g_gtos_setting_menu_entries g_gtos_setting_list_entries_eu
#define g_gtos_setting_entry_flags g_gtos_setting_compat_flags_eu
#define g_gtos_setting_ui_flags g_gtos_setting_list_ops_eu
#define g_gtos_setting_delete_mode g_gtos_setting_delete_mode_eu
#endif

extern char k_gtmain_mc_files_free_fmt[];
extern char k_gtos_replay_delete_prompt[];
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtos_replay_delete_prompt_negcon[];
#endif
extern struct ScrollMenu g_gtos_setting_list_menu_state;
extern unsigned short g_gtos_setting_new_slot_idx;
extern struct ScrollMenuItem *g_gtos_setting_menu_entries;
extern signed char *g_gtos_setting_entry_flags;
extern char g_gtos_setting_ui_flags[3];
extern char g_gtos_setting_delete_mode;
extern char *g_gtos_active_menu_ctx;

int menu_palette_color();
int pack_gray_rgb();
int menu_pulse_channel();
int draw_text_kerned();
void scroll_menu_draw();
void setting_list_draw_status();
void setting_list_draw_row();
void bmp_font_select();
void font_set_code();
void bmp_font_set_color();
int font_string_width_gtos();
int bmp_font_draw_string();
int crt_sprintf_gtos_alias();

void setting_save_list_draw_us(struct SettingData *file, int ot, int x, int y, int state, int bright)
{
    struct MenuLayout layout;
    char text[128];
    struct MenuLayout *rows;
    unsigned char *alpha;
    char *prompt;
    int count = 0;
    int i;
    int half_bright;
    int width;
    struct SettingEntry *entries;

    prompt = k_gtos_replay_delete_prompt;
    if ((((struct MenuContext *)g_gtos_active_menu_ctx)->pad_raw[0][1] & 0xf0) == PAD_TYPE_NEGCON) {
#if defined(VERSION_US) || defined(VERSION_EU)
        prompt += 31;
#else
        prompt = k_gtos_replay_delete_prompt_negcon;
#endif
    }

    entries = file->entries;
    for (i = 0; i < SETTING_SLOTS; i++) {
        if (entries[i].used != 0) {
            count++;
        }
    }

    crt_sprintf_gtos_alias(text, k_gtmain_mc_files_free_fmt, SETTING_SLOTS - count, SETTING_SLOTS);
    font_set_code(0);
    half_bright = bright >> 1;
    bmp_font_set_color(menu_palette_color(6, half_bright));
    bmp_font_select(1);
    width = font_string_width_gtos(1, text);
    bmp_font_draw_string(ot, x + 304 - width, y + 180, text);

    if (g_gtos_setting_delete_mode != 1) {
        bmp_font_set_color(pack_gray_rgb(menu_pulse_channel(0, half_bright)));
        draw_text_kerned(ot, x + 24, y + 41, prompt, 0);
    }

    rows = &layout; /* kept: the plain form compiles differently; cause not established */
    scroll_menu_draw(ot, &g_gtos_setting_list_menu_state, x + 160, y + 59, state, bright, 1, rows);
    font_set_code(2);

    alpha = layout.alpha;
    for (i = 0; ; i++) {
        int item = layout.idx[i];
        int selected;
        if (item < 0) {
            break;
        }
        selected = 0;
        if (item == g_gtos_setting_list_menu_state.selected) {
            selected = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
            font_set_code(2);
            bmp_font_select(2);
            bmp_font_set_color(pack_gray_rgb(bright >> 1));
            setting_list_draw_status(ot, x + 160, y + 192, g_gtos_setting_entry_flags[layout.idx[i]]);
#else
            setting_list_draw_status(ot, x + 160, y + 192, g_gtos_setting_entry_flags[item]);
#endif
        }
        if ((item == g_gtos_setting_new_slot_idx) & (g_gtos_setting_ui_flags[0] == 1)) {
            int brightness = alpha[i];
            if (g_gtos_setting_delete_mode != 0) {
                brightness >>= 1;
            }
            setting_list_draw_row(ot, rows->x[i], rows->y[i], brightness, -1, 1, selected, 1);
        } else {
            setting_list_draw_row(ot, rows->x[i], rows->y[i], alpha[i], (int)g_gtos_setting_menu_entries[layout.idx[i]].data, g_gtos_setting_entry_flags[layout.idx[i]], selected, 1);
        }
    }
}
