extern char carinfo_mode;
extern int carinfo_item;
const char k_gtmenu_drivetrain_rr_str[4] = "RR";
const char k_gtmenu_drivetrain_mr_str[4] = "MR";
const char k_gtmenu_drivetrain_4wd_str[4] = "4WD";
const char k_gtmenu_drivetrain_ff_str[4] = "FF";
const char k_gtmenu_drivetrain_fr_str[4] = "FR";
extern char *drive_type_names[];
extern int carinfo_blink_timer;
extern char g_gtmenu_carinfo_color_names[];
extern unsigned short g_gtmenu_carinfo_racemod_flag;
extern char g_gtmenu_carinfo_perf_stats[];
extern short g_gtmenu_carinfo_car_weight;
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmenu_lang_unit_mode;
extern char *k_gtmenu_unit_kg_ptr;
extern char *k_gtmenu_unit_lb_ptr;
extern char g_gtmenu_loc_price_label[];
extern char g_gtmenu_loc_drivetrain_label[];
extern char g_gtmenu_loc_power_unit_label[];
int convert_ps_to_hp();
int convert_weight_units();
static __inline__ int is_imperial_units(void)
{
    return *(unsigned char *)&g_gtmenu_lang_unit_mode == 0;
}
#endif
void draw_logo();
#ifdef VERSION_EU
#define Y_OFF_15B6C 16
#else
#define Y_OFF_15B6C 0
#endif
void menu_font_select();
void menu_font_set_color();
int menu_font_measure_text();
void menu_font_draw_text();
void font_print_amount();
int darken_box();
void pulse_box();
int get_front_ot();
int car_preview_get_color_gtmenu();
int car_preview_color_count_gtmenu();
void crt_sprintf_gtos_alias();

typedef union {
    struct {
        short x0;
        short y0;
        short x1;
        short y1;
    } s;
    int w[2];
} CarInfoOverlayBox;

void carinfo_draw_overlay(void)
{
    int ot = get_front_ot();
    unsigned char *car = *(unsigned char **)(carinfo_item + 0x0c);
#if defined(VERSION_US) || defined(VERSION_EU)
    char *hp_unit;
    char *wt_unit;
#endif
    char buf[128];
    CarInfoOverlayBox r, t0, t1, t2;
    int x;
    int y;
    int dy = 30;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (is_imperial_units()) {
        hp_unit = g_gtmenu_loc_power_unit_label;
        wt_unit = k_gtmenu_unit_lb_ptr;
    } else {
        hp_unit = g_gtmenu_loc_power_unit_label;
        wt_unit = k_gtmenu_unit_kg_ptr;
    }
#endif

    menu_font_set_color(0x808080);
    menu_font_select(0);

    x = 128;
    y = 98 + Y_OFF_15B6C;
    if (g_gtmenu_carinfo_racemod_flag == 0) {
        const char *name = g_gtmenu_carinfo_color_names + (car_preview_get_color_gtmenu(0) << 6);
        if (name != 0) {
            menu_font_draw_text(ot, x, y, name);
        } else {
            menu_font_draw_text(ot, x, y, "Unknown");
        }
    }

    y = 0x114 + Y_OFF_15B6C;
    if (*(unsigned char *)(carinfo_item + 0x15) != 0) {
        t0.s.x0 = 0x209;
        t0.s.y0 = 0x12a + Y_OFF_15B6C;
        t0.s.x1 = 0x264;
        t0.s.y1 = 0x185 + Y_OFF_15B6C;
        r = t0;
        darken_box(ot, &r, 0x60);
    } else if (*(signed char *)&carinfo_mode != 2) {
        int col = 0x80;
        if (carinfo_blink_timer >= 0x1b) {
            col = 0x8080;
        }
        menu_font_set_color(col);
        menu_font_select(0);
#if defined(VERSION_US) || defined(VERSION_EU)
        menu_font_draw_text(ot, 0x6c, y, g_gtmenu_loc_price_label);
        x = menu_font_measure_text(0, g_gtmenu_loc_price_label) + 0x7c;
#else
        menu_font_draw_text(ot, 0x6c, y, "PRICE: ");
        x = menu_font_measure_text(0, "PRICE: ") + 0x6c;
#endif
        if (*(int *)(carinfo_item + 0x10) == 0) {
            font_print_amount((void *)ot, x, y, 0, (long long)(unsigned int)*(int *)(car + 0x184));
        } else {
            font_print_amount((void *)ot, x, y, 0, (long long)*(int *)(carinfo_item + 0x10));
        }
    }

    menu_font_set_color(0x808080);
    menu_font_select(1);
    x = 0x6c;
    y += dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(buf, "%s %s", g_gtmenu_loc_drivetrain_label, drive_type_names[car[0x8a]]);
#else
    crt_sprintf_gtos_alias(buf, "TYPE %s", drive_type_names[car[0x8a]]);
#endif
    menu_font_draw_text(ot, x, y, buf);

    y += dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%d%s", convert_ps_to_hp(*(unsigned short *)(car + 0x198)), hp_unit);
    } else {
        crt_sprintf_gtos_alias(buf, "%d%s", convert_ps_to_hp(*(unsigned short *)g_gtmenu_carinfo_perf_stats), hp_unit);
    }
#else
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%dps", *(unsigned short *)(car + 0x1b4));
    } else {
        crt_sprintf_gtos_alias(buf, "%dps", *(unsigned short *)g_gtmenu_carinfo_perf_stats);
    }
#endif
    menu_font_draw_text(ot, x, y, buf);

    y += dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%d%s\n", convert_weight_units(*(unsigned short *)(car + 0x5a)), wt_unit);
    } else {
        crt_sprintf_gtos_alias(buf, "%d%s\n", convert_weight_units(g_gtmenu_carinfo_car_weight), wt_unit);
    }
#else
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%dkg\n", *(unsigned short *)(car + 0x5a));
    } else {
        crt_sprintf_gtos_alias(buf, "%dkg\n", g_gtmenu_carinfo_car_weight);
    }
#endif
    menu_font_draw_text(ot, x, y, buf);

    if (*(unsigned char *)&carinfo_mode == 1 || *(unsigned char *)&carinfo_mode == 2) {
        t1.s.x0 = 0x1e0;
        t1.s.y0 = 0x3c + Y_OFF_15B6C;
        t1.s.x1 = 0x265;
        t1.s.y1 = 0x5b + Y_OFF_15B6C;
        t0 = t1;
        darken_box(ot, &t0, 0xff);
    }

    if (*(signed char *)&carinfo_mode == 0) {
        t2.s.x0 = 0x62;
        t2.s.y0 = 0xdb + Y_OFF_15B6C;
        t2.s.x1 = 0xb9;
        t2.s.y1 = 0x10a + Y_OFF_15B6C;
        t1 = t2;
        if (car_preview_color_count_gtmenu(0) >= 2) {
            pulse_box(ot, &t1, 0);
        } else {
            darken_box(ot, &t1, 0x60);
        }
    }

    draw_logo(ot, 0x160, 0xf0 + Y_OFF_15B6C);
    carinfo_blink_timer++;
    if (carinfo_blink_timer >= 0x38) {
        carinfo_blink_timer = 0;
    }
}
