#ifdef VERSION_EU
#include <stdio.h>
#include <string.h>

typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) Rect;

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

extern char g_gtos_eu_replay_new_file_label[];
extern char g_gtos_eu_replay_exit_entry_label[];
extern char g_gtos_eu_replay_ok_entry_label[];
extern char g_gtos_eu_replay_time_trial_label[];
extern char g_gtos_eu_replay_accel_400m_label[];
extern char g_gtos_eu_replay_accel_1000m_label[];
extern char g_gtos_eu_replay_max_speed_label[];
extern char g_gtos_eu_replay_test_course_label[];
extern char g_gtos_eu_replay_license_label[];
extern char g_gtos_eu_replay_license_b_fmt[];
extern char g_gtos_eu_replay_license_a_fmt[];
extern char g_gtos_eu_replay_license_ia_fmt[];
extern char g_gtos_eu_mc_sector_unit_str[];
extern char *g_gtos_cup_event_names_eu[];
extern char *g_gtos_replay_event_mode_strs_eu[];
extern int g_gtos_replay_list_entries_eu;
extern int g_gtos_replay_delete_tint_eu;
extern int g_gtos_replay_dim_ineligible_eu;
extern char g_gtos_replay_delete_anim_eu[];
extern struct ReplayHeader *g_gtos_eu_replay_header_ptr;

char *strip_arcade_prefix();
int menu_palette_color();
int pack_gray_rgb();
int menu_pulse_channel();
void draw_time(int, int, int, unsigned char *);
int draw_text_kerned(int, int, int, int, int);
int font_text_width_spaced(int, int, int);
void string_truncate_ellipsis_eu(char *, int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);
int machine_name(int);
void bmp_font_select();
void font_set_code();
void bmp_font_set_color();
int font_string_width_gtos();
int bmp_font_draw_string();
char *format_lap_time(char *, unsigned int);
void *add_rect_outline();
int course_display_name_eu(int);
int crt_strcpy();
int crt_sprintf_gtos_alias(char *, const char *, ...);

void replay_item_draw_eu(int ot, int x, int y, int alpha, int item, int selected, int mode, int show_sectors)
{
    Rect rect;
    char car_name[256];
    char license_buf[256];
    char text_buf[256];
    char time_buf[16];
    char sector_buf[32];
    int draw_y;
    int draw_x;
    char *title;
    char *mode_str;
    char *course_str;
    int is_entry = 0;
    int sectors = 0;
    int kind;
    int bg_alpha;
    struct ReplayHeader *header = g_gtos_eu_replay_header_ptr;

    if (*(unsigned char *)g_gtos_replay_delete_anim_eu != 0 && (selected & 1)) {
        int d = 16 - *(unsigned char *)g_gtos_replay_delete_anim_eu;
        x += d * 16;
        alpha -= (alpha * d) / 16;
    }

    kind = ((struct ListItem *)g_gtos_replay_list_entries_eu)[item].f1;
    bg_alpha = alpha;
    if (*(signed char *)&g_gtos_replay_dim_ineligible_eu != 0) {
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
        title = g_gtos_eu_replay_ok_entry_label;
        draw_x = x - (font_string_width_gtos(2, title) >> 1);
        draw_y = y + 9;
        mode_str = course_str = title;
        break;
    case 2:
    case 3:
        title = g_gtos_eu_replay_new_file_label;
        draw_x = x - (font_string_width_gtos(2, title) >> 1);
        draw_y = y + 9;
        mode_str = course_str = title;
        break;
    case 4:
        title = g_gtos_eu_replay_exit_entry_label;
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
            crt_strcpy(car_name, (char *)machine_name(header->records[item].car_id));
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
                        fmt = g_gtos_eu_replay_license_b_fmt;
                        break;
                    case 1:
                        fmt = g_gtos_eu_replay_license_a_fmt;
                        break;
                    default:
                        fmt = g_gtos_eu_replay_license_ia_fmt;
                        break;
                    }
                    crt_sprintf_gtos_alias(license_buf, fmt, test_num + 1);
                    mode_str = g_gtos_eu_replay_license_label;
                    course_str = license_buf;
                }
                break;
            case 5:
                switch (submode) {
                case 0:
                    mode_str = g_gtos_eu_replay_accel_400m_label;
                    break;
                case 1:
                    mode_str = g_gtos_eu_replay_accel_1000m_label;
                    break;
                default:
                    mode_str = g_gtos_eu_replay_max_speed_label;
                    break;
                }
                course_str = g_gtos_eu_replay_test_course_label;
                break;
            case 3:
                mode_str = g_gtos_cup_event_names_eu[submode];
                course_str = (char *)course_display_name_eu(course);
                break;
            case 1:
                if (execMode == 1) {
                    mode_str = g_gtos_eu_replay_time_trial_label;
                    course_str = (char *)course_display_name_eu(course);
                    break;
                }
            default:
                mode_str = g_gtos_replay_event_mode_strs_eu[runMode];
                course_str = (char *)course_display_name_eu(course);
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

    if (*(unsigned char *)g_gtos_replay_delete_anim_eu == 0 && (selected & 1)) {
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
        if (*(signed char *)&g_gtos_replay_delete_tint_eu != 0) {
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
        int y2;

        bmp_font_set_color(menu_palette_color(7, alpha));
        bmp_font_select(1);
        crt_strcpy(text_buf, mode_str);
        string_truncate_ellipsis_eu(text_buf, 112);
        draw_text_kerned(ot, draw_x + 16, draw_y + 18, (int)text_buf, 0);
        crt_strcpy(text_buf, strip_arcade_prefix(course_str));
        string_truncate_ellipsis_eu(text_buf, 120);
        draw_text_kerned(ot, draw_x + 144, draw_y + 18, (int)text_buf, 0);
        string_truncate_ellipsis_eu(car_name, 140);
        y2 = draw_y + 28;
        draw_text_kerned(ot, draw_x + 16, y2, (int)car_name, 0);
        bmp_font_set_color(menu_palette_color(6, alpha));
        draw_time(ot, draw_x + 170, y2, (unsigned char *)time_buf);

        if (show_sectors != 0) {
            crt_sprintf_gtos_alias(sector_buf, "%d", sectors);
            draw_text_kerned(ot, draw_x + 234 - font_text_width_spaced(1, (int)sector_buf, 0), y2, (int)sector_buf, 0);
            draw_text_kerned(ot, draw_x + 236, y2, (int)g_gtos_eu_mc_sector_unit_str, 0);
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

asm("\t.globl\treplay_item_draw_jp\nreplay_item_draw_jp = replay_item_draw_eu\n");

char g_gtos_replay_list_menu_state[16] = { 0, 0, 0, 4, 0, 0, 0, 0, 0, 36, 4, 1, 0, 0, 0, 0 };

extern char g_rpl_mc_str_0[], g_rpl_mc_str_1[], g_rpl_mc_str_2[], g_rpl_mc_str_3[], g_rpl_mc_str_4[], g_rpl_mc_str_5[], g_rpl_mc_str_6[], g_rpl_mc_str_7[], g_rpl_mc_str_8[];
extern char g_tune_empty[];

char *k_gtos_replay_mc_action_table[6][5] = {
    { (char *)g_rpl_mc_str_0, (char *)g_rpl_mc_str_1, (char *)g_rpl_mc_str_2, (char *)g_rpl_mc_str_3, (char *)g_rpl_mc_str_3 },
    { (char *)g_rpl_mc_str_4, (char *)g_rpl_mc_str_1, (char *)g_rpl_mc_str_2, g_tune_empty, (char *)g_rpl_mc_str_5 },
    { (char *)g_rpl_mc_str_6, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)g_rpl_mc_str_4, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7 },
    { (char *)g_rpl_mc_str_8, (char *)g_rpl_mc_str_8, (char *)g_rpl_mc_str_8, g_tune_empty, g_tune_empty },
};

char g_gtos_mc_osk_edit_state[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 31, 0, 0, 0, 0, 0 };
char g_tune_empty[4] = "";

extern char g_eu_cup_bss_0[], g_eu_cup_bss_1[], g_eu_cup_bss_2[], g_eu_cup_bss_3[], g_eu_cup_bss_4[], g_eu_cup_bss_5[], g_eu_cup_bss_6[], g_eu_cup_bss_7[], g_eu_cup_bss_8[], g_eu_cup_bss_9[], g_eu_cup_bss_10[], g_eu_cup_bss_11[], g_eu_cup_bss_12[], g_eu_cup_bss_13[], g_eu_cup_bss_14[], g_eu_cup_bss_15[], g_eu_cup_bss_16[], g_eu_cup_bss_17[];
extern char g_eu_cup_empty[];
char *g_gtos_cup_event_names_eu[26] = {
    g_eu_cup_bss_0, g_eu_cup_bss_1, g_eu_cup_bss_2, g_eu_cup_bss_3,
    g_eu_cup_bss_4, g_eu_cup_bss_5, g_eu_cup_bss_6, g_eu_cup_bss_7,
    g_eu_cup_bss_8, g_eu_cup_bss_9, g_eu_cup_bss_10, g_eu_cup_bss_10,
    g_eu_cup_bss_10, g_eu_cup_bss_10, g_eu_cup_bss_10, g_eu_cup_bss_11,
    g_eu_cup_bss_12, g_eu_cup_bss_13, g_eu_cup_bss_14, g_eu_cup_bss_15,
    g_eu_cup_bss_16, g_eu_cup_bss_17, (char *)g_eu_cup_empty, (char *)g_eu_cup_empty,
    (char *)g_eu_cup_empty, (char *)g_eu_cup_empty,
};
asm(
    "\t.globl\tg_gtos_replay_list_menu_eu\ng_gtos_replay_list_menu_eu = g_gtos_replay_list_menu_state\n"
    "\t.globl\tg_gtos_replay_list_cursor_eu\ng_gtos_replay_list_cursor_eu = g_gtos_replay_list_menu_state + 1\n"
    "\t.globl\tg_gtos_replay_list_menu_cursor\ng_gtos_replay_list_menu_cursor = g_gtos_replay_list_menu_state + 1\n"
    "\t.globl\tk_gtmain_empty_text_label\nk_gtmain_empty_text_label = g_tune_empty\n"
);
#endif
