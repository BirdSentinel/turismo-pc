#if !defined(VERSION_US) && !defined(VERSION_EU)
extern const char ps_format[];
extern char g_gtmenu_part_preview_car_visible;
extern int g_gtmenu_part_preview_car_spin;
#define SHOW_CAR_FLAG_1D13C g_gtmenu_part_preview_car_visible
#define SHOW_CAR_ARG_1D13C g_gtmenu_part_preview_car_spin
#else
extern char dash_text[];
extern char g_gtmenu_tune_preview_visible;
extern int g_gtmenu_tune_preview_rot_step;
extern char g_gtmenu_loc_already_owned_label[];
extern char g_gtmenu_loc_power_unit_label[];
int menu_font_measure_text();
int convert_ps_to_hp();
#define SHOW_CAR_FLAG_1D13C g_gtmenu_tune_preview_visible
#define SHOW_CAR_ARG_1D13C g_gtmenu_tune_preview_rot_step
#endif
extern signed char g_gtmenu_part_already_owned;
extern int g_gtmenu_part_unavailable;
extern int g_gtmenu_tune_stats_before;
extern int g_gtmenu_tune_stats_after;
extern int g_gtmenu_tune_selected_part_ptr;
extern unsigned short g_gtmenu_cur_page_id;
extern short g_gtmenu_cur_page_sub_id;
int part_get_price();
void menu_font_select();
void menu_font_set_color();
int menu_font_draw_text();
int insert_commas();
int darken_box();
void pulse_box();
void draw_unfitted_power();
void car_preview_rotate_yaw();
void car_preview_set_viewport();
int car_preview_draw();
#if !defined(VERSION_US) && !defined(VERSION_EU)
void draw_menu_icon();
#endif
void crt_sprintf_gtos_alias();

#ifdef VERSION_EU
#define PAL_Y_OFF_1D13C 16
#else
#define PAL_Y_OFF_1D13C 0
#endif

typedef union {
    struct {
        short x;
        short y;
    } s;
    int raw;
} ShopPartScreenPoint;

typedef struct {
    ShopPartScreenPoint tl;
    ShopPartScreenPoint br;
} ShopPartScreenBox;

typedef union {
    struct {
        short x0;
        short y0;
        short x1;
        short y1;
    } s;
    int w[2];
} ShopPartRect;

void draw_shop_part_info(int ot)
{
    short sel = *(unsigned short *)&g_gtmenu_cur_page_sub_id;
#if defined(VERSION_US) || defined(VERSION_EU)
    char *unit = g_gtmenu_loc_power_unit_label;
#endif
    int val = 0;
    char buf1[128];
    char buf2[128];
    ShopPartRect r, t0;
    struct { short x, y; } pos;
    ShopPartRect t1, t2;

#if defined(VERSION_US) || defined(VERSION_EU)
    pos.x = 0x1fe;
#else
    pos.x = 0x17e;
#endif
    pos.y = 0x130;
    if (sel >= 0x2a && sel <= 0x31) {
        pos.y = 0x14c;
    } else if (sel >= 1 && sel <= 0x15) {
        pos.y = 0x162;
    } else if (sel >= 0x16 && sel <= 0x19) {
        pos.y = 0x16d;
    }
#ifdef VERSION_EU
    pos.y += 16;
#endif

    if (g_gtmenu_cur_page_id >= 0xa5 && g_gtmenu_cur_page_id < 0x28f) {
#if !defined(VERSION_US) && !defined(VERSION_EU)
        int bx, by;
#endif
        if (g_gtmenu_tune_selected_part_ptr != 0) {
            val = part_get_price(g_gtmenu_tune_selected_part_ptr);
        }
        menu_font_set_color(0x808080);
        menu_font_select(0);

#if defined(VERSION_US) || defined(VERSION_EU)
        t0.s.x0 = 0x209;
        t0.s.y0 = 0x12b + PAL_Y_OFF_1D13C;
        t0.s.x1 = 0x264;
        t0.s.y1 = 0x186 + PAL_Y_OFF_1D13C;
        r = t0;

        if (*(unsigned char *)&g_gtmenu_part_unavailable != 0) {
            menu_font_set_color(0x807040);
            pos.x = 0x1fe - menu_font_measure_text(0, dash_text);
            menu_font_draw_text(ot, pos.x, pos.y, dash_text);
            pos.x = 0x1fe;
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            darken_box(ot, &r, 0x60);
        } else if (*(unsigned char *)&g_gtmenu_part_already_owned != 0) {
            menu_font_set_color(0x807040);
            pos.x = 0x1fe - menu_font_measure_text(0, g_gtmenu_loc_already_owned_label);
            menu_font_draw_text(ot, pos.x, pos.y, g_gtmenu_loc_already_owned_label);
            pos.x = 0x1fe;
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            darken_box(ot, &r, 0x60);
        } else {
            val = (unsigned int)val / 100;
            crt_sprintf_gtos_alias(buf1, "%d", val);
            insert_commas(buf2, buf1);
            pos.x = 0x1fe - menu_font_measure_text(0, buf2);
            menu_font_draw_text(ot, pos.x, pos.y, buf2);
            if (sel >= 0x1a && sel <= 0x29) {
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, "%d%s", convert_ps_to_hp(*(unsigned short *)&g_gtmenu_tune_stats_before), unit);
                pos.x = 0x1fe - menu_font_measure_text(0, buf1);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, "%d%s", convert_ps_to_hp(*(unsigned short *)&g_gtmenu_tune_stats_after), unit);
                pos.x = 0x1fe - menu_font_measure_text(0, buf1);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
            }
            if (sel == 0x19) {
                t2.s.x0 = 0x62;
                t2.s.y0 = 0xdb + PAL_Y_OFF_1D13C;
                t2.s.x1 = 0xb9;
                t2.s.y1 = 0x10a + PAL_Y_OFF_1D13C;
                t1 = t2;
                pulse_box(ot, &t1, 0);
            }
        }
#else
        bx = 0x209;
        by = 0x12b;
        t0.s.x0 = bx;
        t0.s.y0 = by;
        t0.s.x1 = 0x262;
        t0.s.y1 = 0x184;
        r = t0;

        if (*(unsigned char *)&g_gtmenu_part_unavailable != 0) {
            menu_font_set_color(0x807040);
            menu_font_draw_text(ot, pos.x, pos.y, "Nothing");
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            darken_box(ot, &r, 0x60);
        } else if (*(unsigned char *)&g_gtmenu_part_already_owned != 0) {
            menu_font_set_color(0x807040);
            menu_font_draw_text(ot, pos.x, pos.y, "Already");
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            draw_menu_icon(ot, bx, by, 0x16);
        } else {
            crt_sprintf_gtos_alias(buf1, "%d", val);
            insert_commas(buf2, buf1);
            menu_font_draw_text(ot, pos.x, pos.y, buf2);
            if (sel >= 0x1a && sel <= 0x29) {
                pos.x += 0x42;
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, ps_format, *(unsigned short *)&g_gtmenu_tune_stats_before);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, ps_format, *(unsigned short *)&g_gtmenu_tune_stats_after);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
            }
            if (sel == 0x19) {
                t2.s.x0 = 0x62;
                t2.s.y0 = 0xdb;
                t2.s.x1 = 0xb9;
                t2.s.y1 = 0x10a;
                t1 = t2;
                pulse_box(ot, &t1, 0);
            }
        }
#endif
        if (*(unsigned char *)&SHOW_CAR_FLAG_1D13C != 0) {
            *(ShopPartScreenBox *)&t0 = (ShopPartScreenBox){
                (ShopPartScreenPoint){ { 0xa0, 0x37 + PAL_Y_OFF_1D13C } },
                (ShopPartScreenPoint){ { 0x1ca, 0xf2 } }
            };
            car_preview_rotate_yaw(*(short *)&SHOW_CAR_ARG_1D13C);
            car_preview_set_viewport(&t0);
            car_preview_draw(0);
        }
    }
}
