#include "scroll_menu.h"
extern struct ScrollMenu replay_menu;

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
unsigned char *g_gtos_replay_menu_desc_ptrs[5] = {
    (unsigned char *)(g_gtos_loc_strings_buf + 0x1ad2), (unsigned char *)(g_gtos_loc_strings_buf + 0x1ae6),
    (unsigned char *)(g_gtos_loc_strings_buf + 0x1b04), (unsigned char *)(g_gtos_loc_strings_buf + 0x1b29),
    (unsigned char *)(g_gtos_loc_strings_buf + 0x1b22),
};
#else
extern char k_gtos_jp_replay_watch_help[];
extern char k_gtos_jp_replay_rename_help[];
extern char k_gtos_jp_replay_delete_help[];
extern char k_gtos_jp_replay_demo_help[];
extern char k_gtos_jp_replay_exit_help[];
unsigned char *g_gtos_replay_menu_desc_ptrs[5] = {
    (void *)&k_gtos_jp_replay_watch_help, (void *)&k_gtos_jp_replay_rename_help, (void *)&k_gtos_jp_replay_delete_help, (void *)&k_gtos_jp_replay_demo_help,
    (void *)&k_gtos_jp_replay_exit_help,
};
extern char g_gtos_strings_jp[];
struct {
    unsigned int flags;
    char *label;
} g_gtos_replay_menu_items_jp[5] = {
    { 0x0000050c, g_gtos_strings_jp + 0x126c },
    { 0x0000000c, g_gtos_strings_jp + 0x127c },
    { 0x0000040c, g_gtos_strings_jp + 0x12a4 },
    { 0x0000170c, g_gtos_strings_jp + 0x121c },
    { 0x0000020c, g_gtos_strings_jp + 0x0764 },
};
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
struct {
    unsigned int flags;
    char *label;
} g_gtos_replay_menu_items_west[5] = {
    { 0x0000050c, g_gtos_loc_strings_buf + 0x1a84 },
    { 0x0000000c, g_gtos_loc_strings_buf + 0x1a9a },
    { 0x0000040c, g_gtos_loc_strings_buf + 0x1aba },
    { 0x0000170c, g_gtos_loc_strings_buf + 0x1a31 },
    { 0x0000020c, g_gtos_loc_strings_buf + 0x0835 },
};
#endif

void draw_menu_background(int, int, int, int, int, int);
#if defined(VERSION_US) || defined(VERSION_EU)
void draw_kanji_string_west(int, int, int, int);
int kanji_string_width_west(int);
#else
void draw_kanji_string(void *, int, int, unsigned char *);
int kanji_string_width(int);
#endif
int scroll_menu_total_height(int);
void scroll_menu_draw(int, void *, int, int, int, int, int, int);

#if defined(VERSION_US)
void font_set_code(int);
void bmp_font_select(int);
int pack_gray_rgb(int);
void bmp_font_set_color(int);
#elif defined(VERSION_EU)
void font_set_code(int);
void bmp_font_select(int);
int pack_gray_rgb(int);
void bmp_font_set_color(int);
#endif

int replay_screen_draw(int ot, int x, int y, int state, int shade)
{
    unsigned char *str;
    int panel_offset, label_offset;

    panel_offset = (scroll_menu_total_height((int)&replay_menu) >> 1) - 120;
    scroll_menu_draw(ot, &replay_menu, x + 76,
                  y - panel_offset,
                  state, shade, 0, 0);
    str = g_gtos_replay_menu_desc_ptrs[replay_menu.selected];
#if defined(VERSION_US)
    font_set_code(0);
    bmp_font_select(2);
    shade >>= 1;
    bmp_font_set_color(pack_gray_rgb(shade));
#elif defined(VERSION_EU)
    font_set_code(0);
    bmp_font_select(2);
    shade >>= 1;
    bmp_font_set_color(pack_gray_rgb(shade));
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
    label_offset = (kanji_string_width_west((int)str) >> 1) - 160;
    draw_kanji_string_west(ot, x - label_offset, y + 208, (int)str);
#else
    label_offset = (kanji_string_width((int)str) >> 1) - 160;
    draw_kanji_string((void *)ot, x - label_offset, y + 208, str);
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
    draw_menu_background(ot + 8000, x, y, shade >> 1, shade >> 1, shade >> 1);
#else
    draw_menu_background(ot + 8000, x, y, shade, shade, shade);
#endif
    return 0;
}
