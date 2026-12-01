#include "car_preview.h"
#include "menu_scroll.h"
#include "gt_screen_descriptor.h"
#include "result_menu.h"
#include <stdio.h>
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092870[];
extern char g_jp_str_80092878[];
extern char g_jp_str_800928A4[];
extern char g_jp_str_800928B0[];
extern char g_jp_str_80092BB8[];
extern char g_jp_str_80092BCC[];
extern char g_jp_str_80092BDC[];
extern char g_jp_str_80092F50[];
extern char g_jp_str_80092F54[];
extern char g_jp_str_80092F58[];
#endif

extern struct GTScreenDescriptor result_screen;
asm("\t.extern\tresult_screen, 28\n");
extern unsigned char current_course;
extern short g_gtmain_player_car_ids[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_results_title[];
#endif

void result_start_music(int);
char *strip_arcade_course_prefix(char *);
int car_name_by_index(int);
char *format_race_time(char *, unsigned int);
int course_name_by_index(int);



#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_ordinal_1st_base[];
extern char g_gear_label_1[];
extern char g_gear_label_2[];
extern char g_gear_label_3[];
extern char g_gear_label_4[];
extern char g_gear_label_5[];
char *g_gtmain_west_rank_ordinal_ptrs[6] = {
    g_gtmain_str_ordinal_1st_base, g_gear_label_1, g_gear_label_2, g_gear_label_3, g_gear_label_4, g_gear_label_5,
};
#else
extern char *g_gtmain_west_rank_ordinal_ptrs[];
#endif
extern char k_gtmain_podium_rank_color_table[][4];

void scroll_menu_draw();
void result_draw_time_row();
void draw_text_slide_in_fast();
int menu_layout_find();
void result_draw_names();
int menu_gray_color();
void font_set_face();
void font_set_mode();
void font_set_tint();
int font_string_width();
int crt_sprintf_gtos_alias(char *, const char *, ...);


int result_screen_draw(int ot, int origin_x, int origin_y, int menu_state, int fade)
{
    short list_box[76];
    char buf[32];
    int alpha;
    struct ResultMenu *state;
    int rec2;
    int x_total;
    const char *rank_str;
    int col;
    int y_off1;
    int y_off2;
    int rec1;
    int x_lap;
    int x_list;
    int rank;
    int i;

    y_off1 = 0;
    y_off2 = 0;
    state = &RESULT_MENU;
    switch (RESULT_MENU.mode) {
    case 7:
    case 8:
        y_off1 = 24;
        y_off2 = 16;
        break;
    }

    rank = state->rank;
    if (rank >= 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        switch (rank) {
        case 0:
        case 1:
        case 2:
            rank_str = g_gtmain_west_rank_ordinal_ptrs[rank];
            col = k_gtmain_podium_rank_color_table[rank][(int)state->color_cycle];
            break;
        default:
            crt_sprintf_gtos_alias(buf, g_gtmain_str_results_title + 0x45e, state->rank + 1);
            rank_str = buf;
            col = 3;
            break;
        }
#else
        switch (rank) {
        case 0:
            rank_str = g_jp_str_80092F50;
            col = k_gtmain_podium_rank_color_table[0][(int)state->color_cycle];
            break;
        case 1:
            rank_str = g_jp_str_80092F54;
            col = k_gtmain_podium_rank_color_table[1][(int)state->color_cycle];
            break;
        case 2:
            rank_str = g_jp_str_80092F58;
            col = k_gtmain_podium_rank_color_table[2][(int)state->color_cycle];
            break;
        default:
            crt_sprintf_gtos_alias(buf, g_jp_str_80092BDC, state->rank + 1);
            rank_str = buf;
            col = 3;
            break;
        }
#endif
    } else {
#if defined(VERSION_US) || defined(VERSION_EU)
        rank_str = g_gtmain_str_results_title + 0x445;
#else
        rank_str = g_jp_str_80092BCC;
#endif
        col = 5;
    }

    rec2 = state->new_record & 2;
    rec1 = state->new_record & 1;
    if (rec2) {
        x_total = origin_x + 100;
    } else {
        x_total = origin_x + 148;
    }
    if (rec1) {
        x_lap = origin_x + 100;
#if defined(VERSION_US) || defined(VERSION_EU)
        x_list = origin_x + 164;
#else
        x_list = origin_x + 128;
#endif
    } else {
        x_lap = origin_x + 148;
        x_list = origin_x + 176;
    }
    if (state->timer != 127) {
        x_list = origin_x - 256;
    }

    {
        int dy = y_off2 - 168;
        scroll_menu_draw(ot, &state->scroll, x_list, origin_y - dy, menu_state, fade, 1, list_box);
    }
    font_set_face(1);
    font_set_mode(0);
    result_draw_names(ot, origin_x + 160, origin_y + 48, fade);
    font_set_face(2);
    switch (state->mode) {
    case 7:
    case 8:
        break;
    default:
        if (state->timer >= 54) {
#if defined(VERSION_US) || defined(VERSION_EU)
            draw_text_slide_in_fast(ot, origin_x + 32, origin_y + 72, g_gtmain_str_results_title + 0x424, fade, state->timer - 54, 3);
#else
            draw_text_slide_in_fast(ot, origin_x + 32, origin_y + 72, g_jp_str_80092BB8, fade, state->timer - 54, 3);
#endif
        }
        break;
    }
    font_set_tint(menu_gray_color(fade >> 1));
    if (state->timer >= 78) {
        int dy = y_off1 - 114;
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_text_slide_in_fast(ot, origin_x + 32, origin_y - dy, g_gtmain_str_results_title + 0x38, fade, state->timer - 78, 3);
#else
        draw_text_slide_in_fast(ot, origin_x + 32, origin_y - dy, g_jp_str_800928A4, fade, state->timer - 78, 3);
#endif
    }
    if (state->timer >= 102) {
        int dy = y_off2 - 152;
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_text_slide_in_fast(ot, origin_x + 32, origin_y - dy, g_gtmain_str_results_title + 0x45, fade, state->timer - 102, 3);
#else
        draw_text_slide_in_fast(ot, origin_x + 32, origin_y - dy, g_jp_str_800928B0, fade, state->timer - 102, 3);
#endif
    }
    if (state->total_slide >= 0) {
        int dy = y_off1 - 130;
        result_draw_time_row(ot, x_total, origin_y - dy, state->total_text, fade, state->total_slide, rec2, -1, 0);
    }
    for (i = 0; i < state->laps_shown; i++) {
        int scale = 0;
        int y = (short)menu_layout_find(list_box, i, &alpha);
        if (i == state->laps_shown - 1) {
            scale = state->lap_slide;
            if (scale != 0) {
                y += list_box[0];
            }
        }
        if (y != -256) {
            result_draw_time_row(ot, x_lap, y, state->lap_text[i], alpha << 1, scale, state->lap_record[i], i + 1, 0);
        }
    }
    switch (state->mode) {
    case 7:
    case 8:
        break;
    default:
        font_set_face(3);
        if (state->timer >= 66) {
            int hw = (font_string_width(3, rank_str) >> 1) - 160;
            draw_text_slide_in_fast(ot, origin_x - hw, origin_y + 88, rank_str, fade, state->timer - 66, col);
        }
        break;
    }
    draw_car_preview(ot + 8, origin_x + 160, origin_y + 136, state->car_yaw, 630, 0, 3, 2);
    return 0;
}

int result_screen_init(void)
{
    struct ResultMenu *state = (struct ResultMenu *)g_gtmain_menu_work_area;
    int record = state->new_record & 1;
    unsigned int best = 0;
    int i;

    if (record) {
        switch (state->mode) {
        case 5:
        case 7:
        case 8:
            best = ((unsigned int *)state->lap_records)[3];
            break;
        default:
            best = ((unsigned int *)state->lap_records)[1];
            break;
        }
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    {
        char *title = g_gtmain_str_results_title;
        result_screen.title = title;
        if (state->new_record)
            result_screen.title = title + 10;
    }
#else
    result_screen.title = g_jp_str_80092870;
    if (state->new_record)
        result_screen.title = g_jp_str_80092878;
#endif
    state->car_name = (char *)car_name_by_index(g_gtmain_player_car_ids[0]);
    state->course_name = strip_arcade_course_prefix((char *)course_name_by_index(current_course));
    for (i = 0; i < state->lap_count; i++) {
        unsigned int lap = state->laps[i];
        format_race_time(state->lap_text[i], lap);
        state->lap_record[i] = 0;
        if (record && best == lap)
            state->lap_record[i] = 1;
    }
    format_race_time(state->total_text, state->total);
    state->scroll.count = state->lap_count;
    i = 3;
    if (i >= state->lap_count)
        i = state->lap_count;
    state->scroll.rows = i;
    scroll_menu_reset_gtmain(&state->scroll);
    printf("record %d\n", state->new_record);
    printf("laps %d\n", state->lap_count);
    result_start_music(state->mode);
    return 0;
}
