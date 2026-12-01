#ifdef VERSION_US
extern const char ellipsis_text[4];
extern const char replay_sector_format[8];
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern const char replay_missing_car[4];
#define REPLAY_MISSING_CAR ((char *)replay_missing_car)
#elif defined(VERSION_US)
#define REPLAY_MISSING_CAR ((char *)ellipsis_text)
#else
#define REPLAY_MISSING_CAR "..."
#endif
#ifndef VERSION_US
#define replay_sector_format "%d"
#endif

struct ListItem {
    signed char f0;
    unsigned char f1;
    char pad[6];
};
typedef union {
    struct {
        short x0;
        short y0;
        short x1;
        short y1;
    } e;
    int w[2];
} ReplayEntryBox;

typedef struct {
    char name[34];
    unsigned short sectors;
    unsigned short car_id;
    unsigned char f26;
    unsigned char f27;
    unsigned char f28;
    unsigned char f29;
    unsigned short pad2a;
    int time;
    int tail_padding;
} McReplayEntry;

typedef struct {
    unsigned char hdr[8];
    McReplayEntry items[1];
} McReplayList;

extern signed char g_gtmain_replay_list_delete_active;
extern struct ListItem *g_gtmain_replay_list_items_ptr;
extern char g_tune_empty[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_mc_act_0[];
extern char g_mc_act_1[];
extern char g_mc_act_2[];
extern char g_mc_act_3[];
extern char g_mc_act_4[];
extern char g_mc_act_5[];
extern char g_mc_act_6[];
extern char g_mc_act_7[];
extern char g_mc_act_8[];
#else
extern char g_mc_act_0[];
extern char g_mc_act_1[];
extern char g_mc_act_2[];
extern char g_mc_act_3[];
extern char g_mc_act_4[];
extern char g_mc_act_5[];
extern char g_mc_act_6[];
extern char g_mc_act_7[];
extern char g_mc_act_8[];
#endif
static char *k_gtmain_replay_list_action_prompts[6][5] = {
    { (char *)g_mc_act_0, (char *)g_mc_act_1, (char *)g_mc_act_2, (char *)g_mc_act_3, (char *)g_mc_act_3 },
    { (char *)g_mc_act_4, (char *)g_mc_act_1, (char *)g_mc_act_2, g_tune_empty, (char *)g_mc_act_5 },
    { (char *)g_mc_act_6, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)g_mc_act_4, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)g_mc_act_7, (char *)g_mc_act_7, (char *)g_mc_act_7, (char *)g_mc_act_7, (char *)g_mc_act_7 },
    { (char *)g_mc_act_8, (char *)g_mc_act_8, (char *)g_mc_act_8, g_tune_empty, g_tune_empty },
};
extern char g_gtmain_replay_list_delete_timer[];
extern char *g_gtmain_mc_replay_header_ptr;
extern int g_gtmain_replay_list_dim_slots;
extern int g_gtmain_replay_list_delete_pulse;
extern char k_gtmain_replay_list_str_new_file[];
extern char k_gtmain_replay_list_str_exit[];
extern char k_gtmain_replay_list_str_ok[];
extern char k_gtmain_replay_str_time_attack[];
extern char k_gtmain_replay_str_0_400m[];
extern char k_gtmain_replay_str_0_1000m[];
extern char k_gtmain_replay_str_max_speed[];
extern char k_gtmain_replay_str_test_course[];
extern char k_gtmain_replay_str_license[];
extern char k_gtmain_replay_fmt_license_b[];
extern char k_gtmain_replay_fmt_license_a[];
extern char k_gtmain_replay_fmt_license_ia[];
extern char k_gtmain_replay_str_sector_unit[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern const char *frontend_label_slots[];
#define FRONTEND_LABELS frontend_label_slots
#else
extern char *k_gtmain_cup_event_name_table[];
#define FRONTEND_LABELS k_gtmain_cup_event_name_table
#endif
extern char *k_gtmain_replay_event_type_ptrs[];
int kanji_string_width_gtmain(char *);
void draw_kanji_string_gtmain(int, int, int, char *);
int font_string_width();
int car_name_by_index();
char *crt_strcpy();
int crt_sprintf_gtos_alias();
int course_name_by_index();
int format_race_time();
int menu_pulse_channel_gtmain();
int draw_rect_outline();
void font_set_mode();
int menu_gray_color();
int font_set_tint();
int font_set_face();
int font_print_string();
int menu_palette_color_gtmain();
int draw_spaced_text();
char *strip_arcade_course_prefix();
int crt_strlen();
int font_text_width_spaced_gtos_us();
int crt_strcat();
void draw_time_narrow();
int draw_rect_poly();
int add_tpage_prim();

#if defined(VERSION_US) || defined(VERSION_EU)
int west_label_width(int);
void draw_west_label_if_enabled(int, int, int, int);
void gtmain_string_truncate_ellipsis();
#else
#endif

void mc_replay_entry_draw(void *ctx, int x, int y, int alpha, int index, int flags, int style, int show_size)
{
    ReplayEntryBox entry_box;
    char car_name[256];
    char lic_buf[256];
#if defined(VERSION_US) || defined(VERSION_EU)
    char trunc_buf[256];
#endif
    char time_buf[16];
    char sec_buf[32];
    ReplayEntryBox box;
    int has_detail = 0;
    int sectors = 0;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    int truncated = 0;
#endif
    McReplayList *list = (McReplayList *)g_gtmain_mc_replay_header_ptr;
    int alpha_bg;
    unsigned int type;
    char *title;
    char *str1;
    char *str2;
    int text_x;
    int text_y;

    if (*(unsigned char *)g_gtmain_replay_list_delete_timer != 0 && (flags & 1)) {
        int d = 16 - *(unsigned char *)g_gtmain_replay_list_delete_timer;
        x += d << 4;
        alpha -= (alpha * d) / 16;
    }

    type = g_gtmain_replay_list_items_ptr[index].f1;
    alpha_bg = alpha;
    if (*(signed char *)&g_gtmain_replay_list_dim_slots != 0) {
        if (type == 2 || type == 3) {
            alpha >>= 1;
            alpha_bg >>= 2;
        }
    } else {
        if ((type == 3) | (type == 1)) {
            alpha >>= 1;
            alpha_bg >>= 2;
        }
    }

    switch (type) {
    case 5:
        title = k_gtmain_replay_list_str_ok;
        text_x = x - (font_string_width(2, title) >> 1);
        text_y = y + 9;
        str1 = title;
        str2 = str1;
        goto after_type;
    case 2:
    case 3:
        title = k_gtmain_replay_list_str_new_file;
        text_x = x - (font_string_width(2, title) >> 1);
        text_y = y + 9;
        str1 = title;
        str2 = str1;
        goto after_type;
    case 4:
        title = k_gtmain_replay_list_str_exit;
        text_x = x - (font_string_width(2, title) >> 1);
        text_y = y + 9;
        str1 = title;
        str2 = str1;
        goto after_type;
    case 0:
    case 1:
        break;
    }
    {
        int f26, f28, f29;
        unsigned int f27;
            title = list->items[index].name;
            crt_strcpy(car_name, (char *)car_name_by_index(list->items[index].car_id));
            f29 = list->items[index].f29;
            f26 = list->items[index].f26;
            f28 = list->items[index].f28;
            f27 = list->items[index].f27;
            switch (f28) {
            case 4:
                {
                    char *fmt;
                    f29 = f27 & 0xf;
                    switch (f27 >> 4) {
                    case 0:
                        fmt = k_gtmain_replay_fmt_license_b;
                        break;
                    case 1:
                        fmt = k_gtmain_replay_fmt_license_a;
                        break;
                    default:
                        fmt = k_gtmain_replay_fmt_license_ia;
                        break;
                    }
                    crt_sprintf_gtos_alias(lic_buf, fmt, f29 + 1);
                    str2 = k_gtmain_replay_str_license;
                    str1 = lic_buf;
                }
                break;
            case 5:
                switch (f27) {
                case 0:
                    str2 = k_gtmain_replay_str_0_400m;
                    break;
                case 1:
                    str2 = k_gtmain_replay_str_0_1000m;
                    break;
                default:
                    str2 = k_gtmain_replay_str_max_speed;
                    break;
                }
                str1 = k_gtmain_replay_str_test_course;
                break;
            case 3:
                str2 = (char *)FRONTEND_LABELS[f27];
                str1 = (char *)course_name_by_index(f29);
                break;
            case 1:
                if (f26 == 1) {
                    str2 = k_gtmain_replay_str_time_attack;
                    str1 = (char *)course_name_by_index(f29);
                    break;
                }
            default:
                str2 = k_gtmain_replay_event_type_ptrs[f28];
                str1 = (char *)course_name_by_index(f29);
                break;
            }
            sectors = list->items[index].sectors;
            format_race_time(time_buf, list->items[index].time);
            time_buf[5] = 0;
            text_x = x - 136;
            text_y = y;
            has_detail = 1;
    }
after_type:

    if (*(unsigned char *)g_gtmain_replay_list_delete_timer == 0 && (flags & 1)) {
        int pulse = menu_pulse_channel_gtmain(0, alpha);
        unsigned int col;
        {
            short bx0 = x - 144, by0 = y - 1, bx1 = x + 143, by1 = y + 38;
            box.e.x0 = bx0;
            box.e.y0 = by0;
            box.e.x1 = bx1;
            box.e.y1 = by1;
            entry_box = box;
        }
        if (*(signed char *)&g_gtmain_replay_list_delete_pulse != 0) {
            col = ((((pulse * 63) >> 7) + 127) & 0xff) | 0x022f2f00;
        } else {
            int r = (((pulse * 63) >> 7) + 127) & 0xff;
            int gb = (((pulse * 127) >> 7) + 127) & 0xff;
            col = r | (gb << 8) | (gb << 16) | 0x02000000;
        }
        draw_rect_outline(ctx, &entry_box, col);
    }

    font_set_mode(0);
    font_set_tint(menu_gray_color(alpha));
    font_set_face(2);
    font_print_string(ctx, text_x, text_y, title);

    if (has_detail) {
        font_set_tint(menu_palette_color_gtmain(7, alpha));
        font_set_face(1);
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(trunc_buf, str2);
        gtmain_string_truncate_ellipsis(trunc_buf, 112);
        draw_spaced_text(ctx, text_x + 16, text_y + 18, trunc_buf, 0);
        crt_strcpy(trunc_buf, strip_arcade_course_prefix(str1));
        gtmain_string_truncate_ellipsis(trunc_buf, 120);
        draw_spaced_text(ctx, text_x + 144, text_y + 18, trunc_buf, 0);
        gtmain_string_truncate_ellipsis(car_name, 140);
        draw_spaced_text(ctx, text_x + 16, text_y + 28, car_name, 0);
#else
        draw_spaced_text(ctx, text_x + 16, text_y + 18, str2, 0);
        draw_spaced_text(ctx, text_x + 112, text_y + 18, strip_arcade_course_prefix(str1), 0);
        {
            int len = crt_strlen(car_name);
            while (font_text_width_spaced_gtos_us(1, car_name, 0) >= 140 && --len >= 0) {
                car_name[len] = 0;
                truncated = 1;
            }
            if (truncated) {
                crt_strcat(car_name, REPLAY_MISSING_CAR);
            }
        }
        draw_spaced_text(ctx, text_x + 16, text_y + 28, car_name, 0);
#endif
        font_set_tint(menu_palette_color_gtmain(6, alpha));
        draw_time_narrow(ctx, text_x + 170, text_y + 28, time_buf);
        if (show_size) {
            crt_sprintf_gtos_alias(sec_buf, replay_sector_format, sectors);
            draw_spaced_text(ctx, text_x + 234 - font_text_width_spaced_gtos_us(1, sec_buf, 0), text_y + 28, sec_buf, 0);
            draw_spaced_text(ctx, text_x + 236, text_y + 28, k_gtmain_replay_str_sector_unit, 0);
        }
    }

    {
        unsigned int col;
        {
            short bx0 = x - 144, bx1 = x + 143, by1 = y + 37, by0 = y;
            box.e.x0 = bx0;
            box.e.x1 = bx1;
            box.e.y1 = by1;
            box.e.y0 = by0;
            entry_box = box;
        }
        if (style < 5) {
            if (style >= 3) {
                col = ((((alpha_bg * 63) >> 7) & 0xff) << 8) | ((((alpha_bg * 79) >> 7) & 0xff) << 16) | 0x02000000;
                draw_rect_poly(ctx, &entry_box, col);
                goto done_bg;
            }
        }
        col = (((alpha_bg * 63) >> 7) & 0xff) | ((((alpha_bg * 31) >> 7) & 0xff) << 8) | 0x02000000;
        draw_rect_poly(ctx, &entry_box, col);
    done_bg:;
    }
    add_tpage_prim(ctx, 544);
}

void mc_replay_action_draw(int a0, int a1, int a2, int a3, int a4)
{
    char *str;
    if ((a4 == 0) & (g_gtmain_replay_list_delete_active != 0)) {
        a4 = 1;
    }
    str = k_gtmain_replay_list_action_prompts[g_gtmain_replay_list_items_ptr[a3].f1][a4];
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_west_label_if_enabled(a0, a1 - (west_label_width((int)str) >> 1), a2, (int)str);
#else
    draw_kanji_string_gtmain(a0, a1 - (kanji_string_width_gtmain(str) >> 1), a2, str);
#endif
}
