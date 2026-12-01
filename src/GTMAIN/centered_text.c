extern int g_gtmain_pit_font_clut_b;
void draw_bitmap_font_text(int arg0, int arg1, int arg2, int arg3, unsigned short arg4, int arg5);
int bitmap_font_text_width();

int font_text_width_spaced_gtos_us(int, int, int);
int draw_spaced_text(int, int, int, int, int);
void font_set_face(int);
void font_set_mode(int);
void font_set_tint(unsigned int);

void tune_help_text_draw(int ot, int text, int x, int y, int shade)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int offset = (font_text_width_spaced_gtos_us(2, text, 0) >> 1) - 160;

    x -= offset;
    y += 192;
    shade >>= 1;
    font_set_face(2);
    font_set_mode(2);
    shade &= 0xff;
    font_set_tint(shade | (shade << 8) | (shade << 16));
    draw_spaced_text(ot, x, y - 1, text, 0);
#else
    int offset = (bitmap_font_text_width(text) >> 1) - 160;

    x -= offset;
    y += 190;
    draw_bitmap_font_text(ot, text, x, y, *(unsigned short *)&g_gtmain_pit_font_clut_b, shade);
#endif
}

#include "scroll_menu.h"
#include "gt_screen_descriptor.h"
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_pit_start_qualify[];
extern char k_gtmain_str_machine_setting[];
extern char k_gtmain_str_pit_test_run[];
extern char k_gtmain_pit_str_entry_list[];
extern char k_gtmain_str_menu_exit[];
extern char k_gtmain_pit_str_set_up[];
extern char k_gtmain_pit_str_change_parts[];
extern char k_gtmain_pit_str_save_setting[];
extern char k_gtmain_pit_str_load_setting[];
extern char k_gtmain_jp_help_start_qualify[];
extern char k_gtmain_jp_help_pit_setting[];
extern char k_gtmain_jp_help_test_run[];
extern char k_gtmain_jp_help_entry_list[];
extern char k_gtmain_jp_help_exit_race[];
extern char k_gtmain_jp_help_setup[];
extern char k_gtmain_jp_help_change_parts[];
extern char k_gtmain_jp_help_save_setting[];
extern char k_gtmain_jp_help_load_setting[];
extern char k_gtmain_jp_help_setting_return[];
extern char g_jp_str_80092DC8[];
extern char k_gtmain_jp_qualify_pit_title[];
#else
extern char k_gtmain_mc_files_free_fmt[], g_rpl_lbl_4[], g_gtmain_pitmenu_locale_text_bank[];
extern char g_tune_txt_800765B4[], k_gtmain_mc_load_setting_title[];
#endif
int tune_pit_input(void);
int tune_pit_draw(int, int, int, int, int);
int tune_pit_init(void);
int menu_screen_noop(void);

#if defined(VERSION_US) || defined(VERSION_EU)
struct ScrollMenuItem tune_pit_items[5] = {
    { 12, 4, k_gtmain_mc_files_free_fmt + 0x42 }, { 12, 0, k_gtmain_mc_files_free_fmt + 0x30 },
    { 12, 11, k_gtmain_mc_files_free_fmt + 0x12 }, { 12, 23, k_gtmain_mc_files_free_fmt + 0x85 },
    { 12, 22, g_rpl_lbl_4 },
};
struct ScrollMenu tune_pit_menu = { 5, 0, 5, 6, tune_pit_items, 1, 13, 5, 1, 0 };
char *tune_pit_help[5] = {
    g_tune_txt_800765B4 + 0x63, g_tune_txt_800765B4 + 0x52, g_tune_txt_800765B4 + 0x17,
    g_tune_txt_800765B4 + 0xeb, g_tune_txt_800765B4 + 0xd7,
};
struct ScrollMenuItem tune_file_items[5] = {
    { 12, 9, k_gtmain_mc_files_free_fmt + 0xb6 }, { 12, 10, k_gtmain_mc_files_free_fmt + 0xc8 },
    { 12, 4, k_gtmain_mc_files_free_fmt + 0xe1 }, { 12, 5, k_gtmain_mc_files_free_fmt + 0xfd },
    { 12, 22, k_gtmain_mc_files_free_fmt + 0x119 },
};
struct ScrollMenu tune_file_menu = { 5, 0, 5, 6, tune_file_items, 1, 13, 5, 1, 0 };
char *tune_file_help[5] = {
    g_tune_txt_800765B4 + 0x38, g_tune_txt_800765B4 + 0x25, g_tune_txt_800765B4 + 0x7b,
    g_tune_txt_800765B4 + 0x9c, k_gtmain_mc_load_setting_title + 0x16,
};
struct GTScreenDescriptor tune_pit_screen = {
    0x200, g_gtmain_pitmenu_locale_text_bank + 0x26, tune_pit_input, tune_pit_draw, tune_pit_init, menu_screen_noop, 23,
};
#else
struct ScrollMenuItem tune_pit_items[5] = {
    { 12, 4, k_gtmain_str_pit_start_qualify },
    { 12, 11, k_gtmain_str_machine_setting },
    { 12, 0, k_gtmain_str_pit_test_run },
    { 12, 23, k_gtmain_pit_str_entry_list },
    { 12, 22, k_gtmain_str_menu_exit },
};
struct ScrollMenu tune_pit_menu = { 5, 0, 5, 6, tune_pit_items, 1, 13, 5, 1, 0 };
char *tune_pit_help[5] = { k_gtmain_jp_help_start_qualify, k_gtmain_jp_help_pit_setting, k_gtmain_jp_help_test_run, k_gtmain_jp_help_entry_list, k_gtmain_jp_help_exit_race };
struct ScrollMenuItem tune_file_items[5] = {
    { 12, 9, k_gtmain_pit_str_set_up },
    { 12, 10, k_gtmain_pit_str_change_parts },
    { 12, 4, k_gtmain_pit_str_save_setting },
    { 12, 5, k_gtmain_pit_str_load_setting },
    { 12, 22, g_jp_str_80092DC8 },
};
struct ScrollMenu tune_file_menu = { 5, 0, 5, 6, tune_file_items, 1, 13, 5, 1, 0 };
char *tune_file_help[5] = { k_gtmain_jp_help_setup, k_gtmain_jp_help_change_parts, k_gtmain_jp_help_save_setting, k_gtmain_jp_help_load_setting, k_gtmain_jp_help_setting_return };
struct GTScreenDescriptor tune_pit_screen = {
    0x200, k_gtmain_jp_qualify_pit_title, tune_pit_input, tune_pit_draw, tune_pit_init, menu_screen_noop, 23,
};
#endif
asm("\t.globl g_gtmain_pit_menu_start_label_ptr\ng_gtmain_pit_menu_start_label_ptr = tune_pit_items + 4\n");
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl g_gtmain_pit_menu_setting_row_flags\ng_gtmain_pit_menu_setting_row_flags = tune_pit_items + 16\n");
#else
asm("\t.globl g_gtmain_pit_menu_setting_row_flags\ng_gtmain_pit_menu_setting_row_flags = tune_pit_items + 8\n");
#endif
asm("\t.globl g_gtmain_pit_menu_grid_label_ptr\ng_gtmain_pit_menu_grid_label_ptr = tune_pit_items + 28\n");
asm("\t.globl g_gtmain_pit_menu_grid_help_ptr\ng_gtmain_pit_menu_grid_help_ptr = tune_pit_help + 12\n");
asm("\t.globl g_gtmain_pit_menu_exit_help_ptr\ng_gtmain_pit_menu_exit_help_ptr = tune_pit_help + 16\n");
asm("\t.globl g_gtmain_tune_file_return_label_ptr\ng_gtmain_tune_file_return_label_ptr = tune_file_items + 36\n");
asm("\t.globl g_gtmain_tune_file_menu_cursor\ng_gtmain_tune_file_menu_cursor = tune_file_menu + 1\n");
asm("\t.globl g_gtmain_pit_screen_title_ptr\ng_gtmain_pit_screen_title_ptr = tune_pit_screen + 4\n");
asm("\t.globl g_gtmain_pit_scroll_menu\ng_gtmain_pit_scroll_menu = tune_pit_menu\n");
asm("\t.globl g_gtmain_pit_menu_help_texts\ng_gtmain_pit_menu_help_texts = tune_pit_help\n");
asm("\t.globl g_gtmain_tune_file_scroll_menu\ng_gtmain_tune_file_scroll_menu = tune_file_menu\n");
asm("\t.globl k_gtmain_tune_file_help_texts\nk_gtmain_tune_file_help_texts = tune_file_help\n");
asm("\t.globl g_gtmain_pit_screen_desc\ng_gtmain_pit_screen_desc = tune_pit_screen\n");
