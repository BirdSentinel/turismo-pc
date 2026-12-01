#include "car_preview.h"
#include "result_menu.h"
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092BE4[];
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092870[];
extern char g_jp_str_80092878[];
extern char g_jp_str_80092BB0[];
extern char g_jp_str_80092BB8[];
extern char g_jp_str_80092BC0[];
extern char g_jp_str_80092BCC[];
extern char g_jp_str_80092BDC[];
extern char g_jp_str_80092F50[];
extern char g_jp_str_80092F54[];
extern char g_jp_str_80092F58[];
#endif
extern char *g_gtmain_speed_test_result_title_ptr;
extern char k_gtmain_empty_label_str[];
extern short g_gtmain_player_car_ids[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
extern char *g_gtmain_west_rank_ordinal_ptrs[];
#endif
void result_start_music(int);
int car_name_by_index(int);
int format_race_time();
int crt_sprintf_gtos_alias(char *, const char *, ...);

extern char k_gtmain_podium_rank_color_table[][4];
void result_draw_time_row();
void draw_text_slide_in_fast();
void result_draw_names();
int menu_gray_color();
void font_set_face();
void font_set_mode();
void font_set_tint();
int font_string_width();


int speed_test_result_draw(int ot, int x, int y, int fb_y, int fade)
{
    char buf[32];
    struct ResultMenu *w;
    const char *label;
    const char *rank_str;
    int col;
    int x_val;
    int ranked;
    int is_max;
    int rank;

    rank = RESULT_MENU.rank;
    is_max = RESULT_MENU.mode == 3;
    ranked = rank >= 0;
    w = &RESULT_MENU;
#if defined(VERSION_US) || defined(VERSION_EU)
    label = g_gtmain_loc_string_block + 0xae0;
    if (is_max) {
        label = g_gtmain_loc_string_block + 0xaf2;
    }
#else
    label = g_jp_str_80092BB0;
    if (is_max) {
        label = g_jp_str_80092BC0;
    }
#endif
    if (ranked) {
        x_val = x + 100;
#if defined(VERSION_US) || defined(VERSION_EU)
        switch (rank) {
        case 0:
        case 1:
        case 2:
            rank_str = g_gtmain_west_rank_ordinal_ptrs[rank];
            col = k_gtmain_podium_rank_color_table[rank][(int)RESULT_MENU.color_cycle];
            break;
        default:
            crt_sprintf_gtos_alias(buf, g_gtmain_loc_string_block + 0xb21, w->rank + 1);
            rank_str = buf;
            col = 3;
            break;
        }
#else
        switch (rank) {
        case 0:
            rank_str = g_jp_str_80092F50;
            col = k_gtmain_podium_rank_color_table[0][(int)RESULT_MENU.color_cycle];
            break;
        case 1:
            rank_str = g_jp_str_80092F54;
            col = k_gtmain_podium_rank_color_table[1][(int)RESULT_MENU.color_cycle];
            break;
        case 2:
            rank_str = g_jp_str_80092F58;
            col = k_gtmain_podium_rank_color_table[2][(int)RESULT_MENU.color_cycle];
            break;
        default:
            crt_sprintf_gtos_alias(buf, g_jp_str_80092BDC, w->rank + 1);
            rank_str = buf;
            col = 3;
            break;
        }
#endif
    } else {
        x_val = x + 124;
#if defined(VERSION_US) || defined(VERSION_EU)
        rank_str = g_gtmain_loc_string_block + 0xb08;
#else
        rank_str = g_jp_str_80092BCC;
#endif
        col = 5;
    }

    font_set_face(1);
    font_set_mode(0);
    result_draw_names(ot, x + 160, y + 48, fade);
    font_set_face(2);
    font_set_tint(menu_gray_color(fade >> 1));
    if (w->timer >= 54) {
        draw_text_slide_in_fast(ot, x + 40, y + 80, label, fade, w->timer - 54, 3);
    }
    if (w->timer >= 78) {
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_text_slide_in_fast(ot, x + 40, y + 128, g_gtmain_loc_string_block + 0xae7, fade, w->timer - 78, 3);
#else
        draw_text_slide_in_fast(ot, x + 40, y + 128, g_jp_str_80092BB8, fade, w->timer - 78, 3);
#endif
    }
    if (w->total_slide >= 0) {
        result_draw_time_row(ot, x_val, y + 96, w->total_text, fade, w->total_slide, ranked, -1, is_max);
    }
    font_set_face(3);
    if (w->timer >= 90) {
        int hw = (font_string_width(3, rank_str) >> 1) - 160;
        draw_text_slide_in_fast(ot, x - hw, y + 144, rank_str, fade, w->timer - 90, col);
    }
    draw_car_preview(ot + 8, x + 160, y + 136, w->car_yaw, 630, 0, 3, 2);
    return 0;
}

int speed_test_result_init(void)
{
    struct ResultMenu *state = (struct ResultMenu *)g_gtmain_menu_work_area;

#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_speed_test_result_title_ptr = g_gtmain_loc_string_block + 0x6c3;
    if (RESULT_MENU.rank >= 0) {
        g_gtmain_speed_test_result_title_ptr = g_gtmain_loc_string_block + 0x6cd;
    }
#else
    g_gtmain_speed_test_result_title_ptr = g_jp_str_80092870;
    if (RESULT_MENU.rank >= 0) {
        g_gtmain_speed_test_result_title_ptr = g_jp_str_80092878;
    }
#endif
    RESULT_MENU.car_name = (char *)car_name_by_index(g_gtmain_player_car_ids[0]);
    RESULT_MENU.course_name = k_gtmain_empty_label_str;
    if (RESULT_MENU.mode == 3) {
        if (RESULT_MENU.total > 10000) {
            RESULT_MENU.total = 9999;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_sprintf_gtos_alias(state->total_text, g_gtmain_loc_string_block + 0xb26, RESULT_MENU.total);
#else
        crt_sprintf_gtos_alias(state->total_text, g_jp_str_80092BE4, RESULT_MENU.total);
#endif
    } else {
        format_race_time(state->total_text, RESULT_MENU.total);
    }
    result_start_music(state->mode);
    return 0;
}
