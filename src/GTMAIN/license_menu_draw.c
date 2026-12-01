#include "menu_scroll.h"
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092AA0[];
extern char g_jp_str_80092AB0[];
extern char g_jp_str_80092AB4[];
#endif

char k_gtmain_license_tier_icon_tim[288] = {
#include "content/gtmain_license_tier_icon_tim.inc"
};
struct SessionTierIcon {
    unsigned short tpage, pad;
    unsigned char u, v;
    unsigned short clut;
    unsigned short w, h;
    unsigned short draw_w, draw_h;
};

#define SESSION_TIER_ICONS k_gtmain_license_tier_icons

struct SessionTierIcon SESSION_TIER_ICONS[4] = {
    { 25, 0, 0, 0, 0x4025, 16, 16, 16, 16 },
    { 25, 0, 0, 0, 0x4065, 16, 16, 16, 16 },
    { 25, 0, 0, 0, 0x40a5, 16, 16, 16, 16 },
    { 25, 0, 0, 0, 0x40e5, 16, 16, 16, 16 },
};

struct SessionMenuItem { int flags; char *label; };
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_menu_start[], g_gtmain_str_menu_records[], g_tune_empty[], g_rpl_lbl_4[];
struct SessionMenuItem g_gtmain_license_session_items[6] = {
    { 0x000c, g_gtmain_str_menu_records + 0x14 }, { 0x040c, g_gtmain_str_menu_start + 9 }, { 0x0008, g_tune_empty },
    { 0x050d, g_gtmain_str_menu_records + 0x22 }, { 0x170c, g_gtmain_str_menu_records + 8 }, { 0x160c, g_rpl_lbl_4 },
};
#else
extern char k_gtmain_str_menu_replay[], k_gtmain_str_try_again[], g_tune_empty[];
extern char k_gtmain_str_save_replay[], k_gtmain_str_records_ellipsis[], g_rpl_lbl_4[];
struct SessionMenuItem g_gtmain_license_session_items[6] = {
    { 0x000c, k_gtmain_str_menu_replay }, { 0x040c, k_gtmain_str_try_again }, { 0x0008, g_tune_empty },
    { 0x050d, k_gtmain_str_save_replay }, { 0x170c, k_gtmain_str_records_ellipsis }, { 0x160c, g_rpl_lbl_4 },
};
#endif
extern signed char g_gtmain_license_award_status;
extern signed char g_gtmain_license_current_test_idx;
extern signed char g_gtmain_license_next_test_idx;
extern signed char g_gtmain_license_unlocked_count;
asm("\t.comm\tg_gtmain_quick_menu_show_car_flag, 1\n");
extern signed char g_gtmain_quick_menu_show_car_flag;
struct ScrollMenu g_gtmain_license_session_menu = {
    6, 0, 6, 13, (struct ScrollMenuItem *)g_gtmain_license_session_items, 1, 13, 5, 1, 0, 0, 0,
};
int license_group_test_count();
int license_earlier_tests_passed();
void menu_bgm_play();
void menu_bgm_stop();
void scroll_menu_set_selected_gtmain();
void tim_upload_image();

struct LicenseBadgeRect { short x0, y0, x1, y1; } __attribute__((aligned(4)));
unsigned char *license_group_ranks();
int menu_gray_color();
void draw_sprite();
void font_set_face();
void font_set_mode();
void font_set_tint();
int font_string_width();
int font_print_string();
int draw_rect_outline();
#ifndef VERSION_EU
void draw_license_test_badge(int ot, int x, int y, int col, int n)
{
    char buf[2];
    struct LicenseBadgeRect r;
    struct LicenseBadgeRect t;
    int c;
    short left, top, right, bottom;

    buf[0] = 0;
    buf[1] = 0;
    draw_sprite(&SESSION_TIER_ICONS[license_group_ranks()[n]], ot, x - 8, y + 10, col);
    left = x - 9;
    top = y + 9;
    right = x + 8;
    bottom = y + 26;
    t.x0 = left;
    t.y0 = top;
    t.x1 = right;
    t.y1 = bottom;
    r = t;
    c = (col >> 2) & 0xff;
    draw_rect_outline(ot, &r, c | c << 8 | c << 16);
    font_set_tint(menu_gray_color(col >> 1));
    font_set_face(1);
    font_set_mode(0);
    buf[0] = n + '1';
    font_print_string(ot, x - (font_string_width(2, buf) >> 1), y, buf);
}
#endif

extern char blink_on;
extern unsigned char g_gtmain_active_round_or_license_test;
extern signed char g_gtmain_quick_menu_state[];
extern const char g_gtmain_str_results_title[];
int license_test_names(void);
int menu_palette_color_gtmain();
int menu_pulse_channel_gtmain();
void draw_kanji_string_gtmain();
int kanji_string_width_gtmain();
void draw_license_header();
void draw_full_screen_image();
int draw_spaced_text();
int font_text_width_spaced_gtos_us();
int draw_arrow_right_gtmain();
void draw_arrow_left_gtmain();
void scroll_menu_draw();
int draw_rect_poly();
int crt_sprintf_gtos_alias();

void draw_west_label_if_enabled();
int west_label_width();
void draw_license_test_badge_eu();
void scroll_menu_draw();

int license_menu_draw(int ot, int x, int y, int input, int alpha)
{
    char text[256];
    struct LicenseBadgeRect box, corners;
    int *sessions = (int *)license_test_names();
    int active = 1;
    int color = menu_palette_color_gtmain(0, alpha);
    int session;
    int gray;
    int i, dx;
    int n;
    int width;
    const char *label;
    signed char *state;
    signed char count;

    draw_license_header(ot, x, y, alpha);
    font_set_face(2);
    font_set_mode(0);
    font_set_tint(menu_palette_color_gtmain(6, alpha >> 1));
    session = g_gtmain_active_round_or_license_test;
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(text, g_gtmain_str_results_title + 0x2df, session + 1);
#else
    crt_sprintf_gtos_alias(text, g_jp_str_80092AB4, session + 1);
#endif
    i = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    width = west_label_width(sessions[session]);
#else
    width = kanji_string_width_gtmain(sessions[session]);
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_west_label_if_enabled(ot, (x + 160) - (width >> 1), y + 40, sessions[session]);
#else
    draw_kanji_string_gtmain(ot, (x + 160) - (width >> 1), y + 44, sessions[session]);
#endif
    {
        short left = x, top = y + 42, right = x + 319, bottom = y + 57;
        corners.x0 = left;
        corners.y0 = top;
        corners.x1 = right;
        corners.y1 = bottom;
        box = corners;
    }
    gray = (alpha >> 3) & 255;
    draw_rect_poly(ot, &box, gray | gray << 8 | ((alpha >> 2) & 255) << 16);
    state = g_gtmain_quick_menu_state;
    count = state[13];
    n = count;
    {
    int half;
    int on;
    int label_x, label_y;
    if (i < n) {
        dx = 0;
        do {
            int center = count * 12 - 168;
#ifdef VERSION_EU
            draw_license_test_badge_eu(ot, dx - center, y + 62, alpha, i);
#else
            draw_license_test_badge(ot, dx - center, y + 62, alpha, i);
#endif
            i++;
            count = state[13];
            dx += 24;
        } while (i < count);
    }
    font_set_face(2);
    half = alpha >> 1;
    on = g_gtmain_license_session_menu.selected == 2;
    active = on;
    session = state[11];
    font_set_tint(menu_gray_color(half));
#if defined(VERSION_US) || defined(VERSION_EU)
    label = g_gtmain_str_results_title + 0x2c8;
#else
    label = g_jp_str_80092AA0;
#endif
    width = font_text_width_spaced_gtos_us(2, label, 0);
    label_x = x + 72;
    label_y = y + 132;
    draw_spaced_text(ot, label_x, label_y, label, 0);
    {
        int show = blink_on != 0;
        show &= on;
        if (show) {
            int end_x = x + 72 + width;
            draw_arrow_left_gtmain(ot, end_x - 9, y + 140, color);
            draw_arrow_right_gtmain(ot, end_x + 19, y + 140, color);
        }
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(text, label + 20, session + 1);
#else
    crt_sprintf_gtos_alias(text, g_jp_str_80092AB0, session + 1);
#endif
    font_set_tint(menu_gray_color(half));
    if (active) {
        on = 0;
        font_set_tint(menu_gray_color(menu_pulse_channel_gtmain(0, half)));
    }
    draw_spaced_text(ot, x + 72 + width, label_y, text, 0);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_set_face(1);
    font_set_tint(menu_palette_color_gtmain(6, half));
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
    west_label_width(sessions[session]);
    draw_west_label_if_enabled(ot, x + 80, y + 149, sessions[session]);
#else
    kanji_string_width_gtmain(sessions[session]);
    draw_kanji_string_gtmain(ot, x + 96, y + 149, sessions[session]);
#endif
    color = menu_palette_color_gtmain(4, alpha);
    corners.y0 = y + 162;
    corners.x1 = x + 391;
    corners.y1 = y + 162;
    corners.x0 = label_x;
    box = corners;
    draw_rect_poly(ot + 4, &box, color);
    {
        short left = x + 52, top = y + 142, right = x + 62, bottom = y + 152;
        corners.x0 = left;
        corners.y0 = top;
        corners.x1 = right;
        corners.y1 = bottom;
        box = corners;
    }
    draw_rect_poly(ot + 4, &box, color);
    scroll_menu_height(&g_gtmain_license_session_menu);
#if defined(VERSION_US) || defined(VERSION_EU)
    scroll_menu_draw(ot, &g_gtmain_license_session_menu, label_x, y + 96, input, alpha, 0, 0);
#else
    scroll_menu_draw(ot, &g_gtmain_license_session_menu, label_x, y + 96, input, alpha, 0, 0);
#endif
    alpha = half;
    draw_full_screen_image(ot + 8000, x, y, alpha, alpha, alpha);
    }
    return 0;
}

int license_menu_init(void)
{
    int n;
    int sel;

    tim_upload_image(k_gtmain_license_tier_icon_tim, 0x1000250, -1, 0x1000240, -1, 1);
    n = license_group_test_count();
    g_gtmain_quick_menu_show_car_flag = n;
    if (license_earlier_tests_passed() == 0) {
        n--;
    }
    g_gtmain_license_unlocked_count = n;
    sel = g_gtmain_license_current_test_idx + 1;
    if (sel >= n) {
        sel = n - 1;
    }
    g_gtmain_license_next_test_idx = sel;
    scroll_menu_reset_gtmain(&g_gtmain_license_session_menu);
#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_license_award_status == 0) {
        scroll_menu_set_selected_gtmain(&g_gtmain_license_session_menu, 1);
    }
#endif
    menu_bgm_stop();
    menu_bgm_play(22);
    return 0;
}
