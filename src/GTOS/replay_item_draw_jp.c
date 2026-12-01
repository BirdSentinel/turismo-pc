/* Japan replay list: draws one item, either a saved replay (name, mode, course,
   car, best time, size in sectors) or the New File, Exit or Ok entry. */
#include <stdio.h>
#include <string.h>

#ifndef GTOS_REPLAY_JOINED
typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) Rect;
#endif

struct ReplayRecord {
    char name[34];
    unsigned short blocks;
    unsigned short car_id;
    unsigned char execMode;
    unsigned char submode;
    unsigned char runMode;
    unsigned char course;
    char alignment_gap[2];
    int best_time;
    int edc;
};

struct ReplayHeader {
    unsigned char count;
    char pad;
    unsigned short used;
    unsigned short capacity;
    char before_records_padding[2];
    struct ReplayRecord records[1];
};

struct ListItem {
    signed char f0;
    unsigned char f1;
    char pad[6];
};

extern char k_gtmain_eu_mc_new_file_label[];
extern char k_gtmain_eu_mc_exit_label[];
extern char k_gtos_jp_replay_ok_label[];
extern char k_gtos_jp_replay_time_attack_label[];
extern char k_gtos_jp_replay_accel_400m_label[];
extern char k_gtos_jp_replay_accel_1000m_label[];
extern char k_gtos_jp_replay_max_speed_label[];
extern char k_gtos_jp_replay_test_course_label[];
extern char k_gtos_jp_replay_license_label[];
extern char k_gtos_jp_replay_license_b_fmt[];
extern char k_gtos_jp_replay_license_a_fmt[];
extern char k_gtos_jp_replay_license_ia_fmt[];
extern char k_gtos_jp_mc_sector_unit_str[];
extern char *k_gtos_jp_gt_cup_name_table[];
extern char *k_gtos_replay_run_mode_table[];
extern struct ListItem *g_gtos_replay_list_items;
extern int g_gtos_replay_delete_tint;
extern int g_gtos_replay_delete_filter;
extern char g_gtos_replay_delete_anim[];
extern char *g_gtos_replay_header_ptr;

char *strip_arcade_prefix();
int menu_palette_color();
int pack_gray_rgb();
int menu_pulse_channel();
void draw_time(int, int, int, unsigned char *);
int draw_text_kerned(int, int, int, int, int);
int font_text_width_spaced(int, int, int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);
int car_display_name(int);
void bmp_font_select();
void font_set_code();
void bmp_font_set_color();
int font_string_width_gtos();
#ifndef GTOS_REPLAY_JOINED
int bmp_font_draw_string();
#endif
char *format_lap_time(char *, unsigned int);
void *add_rect_outline();
int get_course_name(int);
int crt_strcpy();
int crt_strcat();
int crt_sprintf_gtos_alias(char *, const char *, ...);
int crt_strlen(const char *);

void replay_item_draw_jp(int ot, int x, int y, int alpha, int item, int selected, int mode, int show_sectors)
{
    Rect rect;
    char car_name[256];
    char license_buf[256];
    char time_buf[16];
    char sector_buf[32];
    int draw_y;
    int draw_x;
    char *title;
    char *mode_str;
    char *course_str;
    int is_entry = 0;
    int sectors = 0;
    int truncated = 0;
    int kind;
    int bg_alpha;
    struct ReplayHeader *header = (struct ReplayHeader *)g_gtos_replay_header_ptr;

    if (*(unsigned char *)g_gtos_replay_delete_anim != 0 && (selected & 1)) {
        int steps = 16 - *(unsigned char *)g_gtos_replay_delete_anim;
        x += steps * 16;
        alpha -= (alpha * steps) / 16;
    }

    kind = g_gtos_replay_list_items[item].f1;
    bg_alpha = alpha;
    if (*(signed char *)&g_gtos_replay_delete_filter != 0) {
        if (kind == 2 || kind == 3) {
            alpha >>= 1;
            bg_alpha >>= 2;
        }
    } else if ((kind == 3) | (kind == 1)) {
        alpha >>= 1;
        bg_alpha >>= 2;
    }

    switch (kind) {
    case 5:
        title = k_gtos_jp_replay_ok_label;
        draw_x = x - (font_string_width_gtos(2, title) >> 1);
        draw_y = y + 9;
        mode_str = course_str = title;
        break;
    case 2:
    case 3:
        title = k_gtmain_eu_mc_new_file_label;
        draw_x = x - (font_string_width_gtos(2, title) >> 1);
        draw_y = y + 9;
        mode_str = course_str = title;
        break;
    case 4:
        title = k_gtmain_eu_mc_exit_label;
        draw_x = x - (font_string_width_gtos(2, title) >> 1);
        draw_y = y + 9;
        mode_str = course_str = title;
        break;
    case 0:
    case 1:
    default:
        {
            unsigned int submode;
            int execMode, runMode;
            register int course __asm__("$6");

            title = header->records[item].name;
            crt_strcpy(car_name, (char *)car_display_name(header->records[item].car_id));
            course = header->records[item].course;
            execMode = header->records[item].execMode;
            runMode = header->records[item].runMode;
            submode = header->records[item].submode;

            switch (runMode) {
            case 4:
                {
                    int test_num = submode & 0xf;
                    char *fmt;
                    switch (submode >> 4) {
                    case 0:
                        fmt = k_gtos_jp_replay_license_b_fmt;
                        break;
                    case 1:
                        fmt = k_gtos_jp_replay_license_a_fmt;
                        break;
                    default:
                        fmt = k_gtos_jp_replay_license_ia_fmt;
                        break;
                    }
                    crt_sprintf_gtos_alias(license_buf, fmt, test_num + 1);
                    mode_str = k_gtos_jp_replay_license_label;
                    course_str = license_buf;
                }
                break;
            case 5:
                switch (submode) {
                case 0:
                    mode_str = k_gtos_jp_replay_accel_400m_label;
                    break;
                case 1:
                    mode_str = k_gtos_jp_replay_accel_1000m_label;
                    break;
                default:
                    mode_str = k_gtos_jp_replay_max_speed_label;
                    break;
                }
                course_str = k_gtos_jp_replay_test_course_label;
                break;
            case 3:
                mode_str = k_gtos_jp_gt_cup_name_table[submode];
                course_str = (char *)get_course_name(course);
                break;
            case 1:
                if (execMode == 1) {
                    mode_str = k_gtos_jp_replay_time_attack_label;
                    course_str = (char *)get_course_name(course);
                    break;
                }
            default:
                mode_str = k_gtos_replay_run_mode_table[runMode];
                course_str = (char *)get_course_name(course);
                break;
            }

            sectors = header->records[item].blocks;
            format_lap_time(time_buf, header->records[item].best_time);
            draw_x = x - 136;
            draw_y = y;
            is_entry = 1;
            time_buf[5] = '\0';
        }
        break;
    }

    if (*(unsigned char *)g_gtos_replay_delete_anim == 0 && (selected & 1)) {
        int pulse = menu_pulse_channel(0, alpha);
        int color;
        {
            short x0 = x - 144;
            short y0 = y - 1;
            short x1 = x + 143;
            short y1 = y + 38;
            Rect t;
            t.x0 = x0;
            t.y0 = y0;
            t.x1 = x1;
            t.y1 = y1;
            rect = t;
        }
        if (*(signed char *)&g_gtos_replay_delete_tint != 0) {
            color = ((((pulse * 63) >> 7) + 127) & 0xff) | 0x022f2f00;
        } else {
            int r = (((pulse * 63) >> 7) + 127) & 0xff;
            int gb = (((pulse * 127) >> 7) + 127) & 0xff;
            color = r | (gb << 8) | (gb << 16) | 0x02000000;
        }
        add_rect_outline(ot, &rect, color);
    }

    font_set_code(0);
    bmp_font_set_color(pack_gray_rgb(alpha));
    bmp_font_select(2);
    bmp_font_draw_string(ot, draw_x, draw_y, title);

    if (is_entry) {
        int mode_y = draw_y + 18;
        int car_y;
        int len;

        bmp_font_set_color(menu_palette_color(7, alpha));
        bmp_font_select(1);
        draw_text_kerned(ot, draw_x + 16, mode_y, (int)mode_str, 0);
        draw_text_kerned(ot, draw_x + 112, mode_y, (int)strip_arcade_prefix(course_str), 0);

        len = crt_strlen(car_name);
        while (font_text_width_spaced(1, (int)car_name, 0) >= 140 && --len >= 0) {
            car_name[len] = '\0';
            truncated = 1;
        }
        if (truncated) {
            crt_strcat(car_name, "...");
        }

        car_y = draw_y + 28;
        draw_text_kerned(ot, draw_x + 16, car_y, (int)car_name, 0);
        bmp_font_set_color(menu_palette_color(6, alpha));
        draw_time(ot, draw_x + 170, car_y, (unsigned char *)time_buf);

        if (show_sectors != 0) {
            crt_sprintf_gtos_alias(sector_buf, "%d", sectors);
            draw_text_kerned(ot, draw_x + 234 - font_text_width_spaced(1, (int)sector_buf, 0), car_y, (int)sector_buf, 0);
            draw_text_kerned(ot, draw_x + 236, car_y, (int)k_gtos_jp_mc_sector_unit_str, 0);
        }
    }

    {
        short x0 = x - 144;
        short y0 = y;
        short x1 = x + 143;
        short y1 = y + 37;
        Rect t;
        t.x0 = x0;
        t.y0 = y0;
        t.x1 = x1;
        t.y1 = y1;
        rect = t;
    }
    switch (mode) {
    case 3:
    case 4:
        add_rect_f4(
            (unsigned int *)ot,
            (unsigned int *)&rect,
            ((((bg_alpha * 63) >> 7) & 0xff) << 8) | ((((bg_alpha * 79) >> 7) & 0xff) << 16) | 0x02000000);
        break;
    default:
        add_rect_f4(
            (unsigned int *)ot,
            (unsigned int *)&rect,
            (((bg_alpha * 63) >> 7) & 0xff) | ((((bg_alpha * 31) >> 7) & 0xff) << 8) | 0x02000000);
        break;
    }
    add_draw_mode((unsigned int *)ot, 0x220);
}
